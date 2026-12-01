"""Cross-game leads only: compare complete code with address fields wildcarded."""
from pathlib import Path
import csv,tomllib,pefile,json,hashlib,argparse
root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--reference',type=Path,default=root.parent.parent/'th12-reconsctruction/th12')
args=parser.parse_args();ref=args.reference.resolve()
for project in [root,ref]:
 target=tomllib.loads((project/'config/target.toml').read_text())['target']
 data=(project/'resources'/target['filename']).read_bytes()
 if len(data)!=target['size'] or hashlib.sha256(data).hexdigest()!=target['sha256']:
  raise ValueError('target identity mismatch: '+str(project))
units=tomllib.loads((ref/'config/match-units.toml').read_text())['units']
accepted={r['unit'] for r in csv.DictReader((ref/'config/matches.csv').open()) if r['status']=='exact'}
a=pefile.PE(str(ref/'resources/th12.exe'));b=pefile.PE(str(root/'resources/th125.exe'));section=b.sections[0];data=section.get_data()[:section.Misc_VirtualSize];base=b.OPTIONAL_HEADER.ImageBase+section.VirtualAddress
inventory=list(csv.DictReader((root/'config/functions.csv').open()));starts={int(r['address'],0):r for r in inventory};findings=[];examined=0
for name,u in units.items():
 if name not in accepted or u['size']<48:continue
 size=u.get('compare_size',u['size']);code=a.get_data(u['target_address']-a.OPTIONAL_HEADER.ImageBase,size)
 fields=u.get('relocations',u.get('linkages',[]))
 skip={i for r in fields for i in range(r['offset'],r['offset']+r.get('width',{'DIR32':4,'REL32':4,'REL16':2,'REL8':1}[r['type']]))}
 spans=[];begin=0
 for i in range(size+1):
  if i==size or i in skip:
   if i>begin:spans.append((begin,i))
   begin=i+1
 if not spans:continue
 left,right=max(spans,key=lambda s:s[1]-s[0])
 if right-left<8:continue
 examined+=1;literal=code[left:right];pos=0
 while (pos:=data.find(literal,pos))>=0:
  start=pos-left;pos+=1
  if start<0 or start+size>len(data):continue
  if any(data[start+i]!=x for i,x in enumerate(code) if i not in skip):continue
  addr=base+start;row=starts.get(addr)
  findings.append(dict(unit=name,reference_address=hex(u['target_address']),target_address=hex(addr),size=u['size'],compare_size=size,source=u['source'],artifact_kind=u['artifact_kind'],address_fields=len(fields),inventory_size=int(row['size']) if row else None,status='structural-lead-only'))
findings.sort(key=lambda x:x['size'],reverse=True)
(root/'.analysis').mkdir(exist_ok=True)
(root/'.analysis/th12-structural-leads.json').write_text(json.dumps(dict(examined=examined,findings=findings),indent=2)+'\n')
print('examined',examined,'accepted TH12 owners; structural leads',len(findings),'unique target entries',len({r['target_address'] for r in findings}))
for r in findings[:25]:print(r['target_address'],r['size'],r['unit'],r['source'],'inventory',r['inventory_size'])
