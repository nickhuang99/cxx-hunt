import subprocess, glob, os, sys
G16="/mnt/sda1/gccdev/install/bin/g++"
G11="/usr/bin/g++"
C13="/usr/local/bin/clang++"
env=dict(os.environ); env["LD_LIBRARY_PATH"]="/mnt/sda1/gccdev/install/lib64"

def run(cc, f, std):
    try:
        p=subprocess.run([cc,std,"-fsyntax-only",f],capture_output=True,text=True,timeout=60,env=env)
    except subprocess.TimeoutExpired:
        return ("TIMEOUT", "")
    o=p.stdout+p.stderr
    if "internal compiler error" in o.lower() or p.returncode in (-11,-6,139,134):
        return ("ICE", o[:400])
    return ("OK" if p.returncode==0 else "FAIL", o)

probes=sorted(glob.glob("gen/*.C"))
print(f"probes: {len(probes)}\n")
diverge=[]; ice=[]
for f in probes:
    for std in ["-std=c++20","-std=c++23"]:
        r16=_=None
        r16,o16 = run(G16,f,std)
        r11,o11 = run(G11,f,std)
        r13,o13 = run(C13,f,std)
        tag=f"{os.path.basename(f)} {std}"
        if "ICE" in (r16,r11,r13):
            ice.append((tag,r16,r11,r13,o16,o11,o13))
        if r16!=r13 or r16!=r11:
            diverge.append((tag,r16,r11,r13,f,std))
print("="*70)
print(f"ICE: {len(ice)}   DIVERGE: {len(diverge)}")
print("="*70)
for tag,a,b,c,o16,o11,o13 in ice:
    print(f"\n### ICE {tag}")
    print(f"  gcc16={a} gcc11={b} clang={c}")
    for nm,o in (("gcc16",o16),("gcc11",o11),("clang",o13)):
        if o: print(f"  ---{nm}---\n   "+o.replace("\n","\n   ")[:500])
print()
for tag,a,b,c,f,std in diverge:
    print(f"{tag:52s} gcc16={a:5s} gcc11={b:5s} clang={c:5s}   {f}")
