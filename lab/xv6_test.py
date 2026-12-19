"""Boot the actual kernel and run its three user programs through the serial console."""
import os,sys,select,shutil,time,subprocess
from runtime import ROOT
os.chdir(ROOT/'xv6')
if not shutil.which('qemu-system-riscv64') or not any(shutil.which(t+'-gcc') for t in ['riscv64-unknown-elf','riscv64-linux-gnu','riscv64-unknown-linux-gnu']):
    sys.exit('Requires QEMU 7.2+ and RISC-V GCC. See the Ubuntu setup in README.md.')
subprocess.run(['make','-j2','kernel/kernel','fs.img'],check=True,timeout=180)
cmd='qemu-system-riscv64 -machine virt -bios none -kernel kernel/kernel -m 128M -smp 1 -nographic -global virtio-mmio.force-legacy=false -drive file=fs.img,if=none,format=raw,id=x0 -device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0'.split()
p=subprocess.Popen(cmd,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
def prompt():
    end=time.monotonic()+30
    buf=b''
    while not buf.rstrip().endswith(b'$'):
        if not select.select([p.stdout],[],[],max(0,end-time.monotonic()))[0]:sys.exit('Kernel timeout')
        chunk=os.read(p.stdout.fileno(),4096)
        if not chunk:sys.exit('QEMU exited before shell prompt')
        sys.stdout.buffer.write(chunk);sys.stdout.flush()
        buf+=chunk
    return buf
try:
    prompt()
    for test,marker in [('prtest',b'Restoring default priority: PASS'),('zcount',b'Zombie count is per-parent: PASS'),('scount',b'Per-process syscall counting: PASS')]:
        p.stdin.write((test+'\n').encode());p.stdin.flush()
        out=prompt()
        if marker not in out or b'FAIL' in out:sys.exit('Failed '+test)
    print('All three xv6 programs passed')
finally:
    p.terminate()
    try:p.wait(timeout=3)
    except subprocess.TimeoutExpired:p.kill();p.wait()
