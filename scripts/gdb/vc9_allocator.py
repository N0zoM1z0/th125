"""Read-only compiler observation; offsets are specific to VC9 RTM C2."""
import gdb
import json
import os

out = open(os.environ['TH125_C2_TRACE'], 'w', buffering=1)
focus = os.environ['TH125_C2_SYMBOL']
preferred = 0x51030000
modules = [line for line in gdb.execute('info sharedlibrary', to_string=True).splitlines()
           if 'c2.dll' in line.lower() and line.split()[0].startswith('0x')]
assert len(modules) == 1, modules
base = int(modules[0].split()[0], 16) - 0x1000
inferior = gdb.selected_inferior()


def va(address):
    return base + address - preferred


def word(address):
    try:
        return int.from_bytes(inferior.read_memory(address, 4), 'little')
    except gdb.MemoryError:
        return None


def reg(name):
    return int(gdb.parse_and_eval('$' + name)) & 0xffffffff


def name_at(address):
    try:
        return bytes(inferior.read_memory(address, 256)).split(b'\0', 1)[0].decode('ascii')
    except (gdb.MemoryError, UnicodeDecodeError):
        return ''


def words(address, size=0x38):
    return [word(address + offset) for offset in range(0, size, 4)] if address else []


def cursor_at(pointer):
    return [pointer - va(0x512515c8), word(pointer)] if pointer else None


def cursor():
    return cursor_at(word(va(0x51253798)))


def emit(event, **fields):
    print(json.dumps(dict(event=event, **fields)), file=out)


requests = updates = visits = 0
last_request = None
active = False
emit('module', base=base, symbol=focus)


class Request(gdb.Breakpoint):
    def stop(self):
        global requests, last_request
        sp = reg('esp')
        operand, node = word(sp + 4), word(sp + 8)
        if not node or not operand:
            raise RuntimeError('unexpected C2 allocator request arguments')
        last_request = requests
        requests += 1
        emit('request', n=last_request, opcode=word(node + 4), node=node,
             caller_rva=word(sp) - base, cursor=cursor(), operand=words(operand),
             src=words(word(node + 0x28)), dst=words(word(node + 0x2c)),
             node_words=words(node))
        return False


class CursorUpdate(gdb.Breakpoint):
    def stop(self):
        global updates
        updates += 1
        emit('cursor', request=last_request, before=cursor(),
             after=cursor_at(reg('eax')), chosen=reg('ebx'))
        return False


request_bp = Request('*0x%x' % va(0x51127b30), internal=True)
cursor_bp = CursorUpdate('*0x%x' % va(0x511f7675), internal=True)
request_bp.enabled = cursor_bp.enabled = False


class Phase(gdb.Breakpoint):
    def stop(self):
        global active, visits, last_request
        record = word(va(0x512562e0))
        name = name_at(word(record + 4)) if record and word(record + 4) else ''
        selected = name == focus
        if selected:
            visits += 1
            last_request = None
        if selected or active:
            emit('focus', active=selected, symbol=name, record=record)
        active = selected
        request_bp.enabled = cursor_bp.enabled = selected
        return False


Phase('*0x%x' % va(0x511540d0), internal=True)


def finished(event):
    emit('end', visits=visits, requests=requests, cursor_updates=updates)
    out.close()


gdb.events.exited.connect(finished)
