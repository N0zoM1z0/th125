// Verify the loaded database identity and every mapped .text byte.
//@category TH125
import ghidra.app.util.headless.HeadlessScript;
import java.security.MessageDigest;
import java.util.HexFormat;
public class VerifyTarget extends HeadlessScript {
    @Override protected void run() throws Exception {
        String[] a = getScriptArgs();
        boolean ok = a.length == 4 && currentProgram.getName().equals("th125.exe") &&
            currentProgram.getExecutableSHA256().equalsIgnoreCase(a[0]) &&
            currentProgram.getImageBase().getOffset() == 0x400000L;
        if (ok) {
            byte[] code = new byte[Integer.parseInt(a[2])];
            int count = currentProgram.getMemory().getBytes(toAddr(a[1]), code);
            String hash = HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(code));
            ok = count == code.length && hash.equalsIgnoreCase(a[3]);
        }
        if (!ok) {
            setHeadlessContinuationOption(HeadlessContinuationOption.ABORT);
            throw new IllegalStateException("TH125 database identity or mapped .text mismatch");
        }
        println("TH125_TARGET_VERIFIED:" + a[0]);
    }
}
