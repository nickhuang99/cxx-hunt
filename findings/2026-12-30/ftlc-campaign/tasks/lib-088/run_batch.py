#!/usr/bin/env python3
"""three-way runner: given a batch dir with <slug>/case.cpp, compile+run with
ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7 at -std=c++11 -O0 in a /tmp sandbox,
write <slug>/cmd.txt and <slug>/result.txt."""
import hashlib, os, subprocess, sys, tempfile, concurrent.futures

FTLC = "/mnt/sda2/clangdev/ftlc/bin/ftlc"
GCC  = "/mnt/sda1/gccdev/install/bin/g++"
CLANG= "/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
RUNLIB = "/mnt/sda1/gccdev/install/lib64"
INC = "/mnt/sda1/gccdev/install/include/c++/16.2.0"
CLANG_INC = ["-nostdinc++","-isystem",INC,"-isystem",INC+"/x86_64-pc-linux-gnu","-isystem",INC+"/backward"]
CLANG_LINK= ["-L"+RUNLIB,"-lstdc++","-lm"]
FLAGS = ["-std=c++11","-O0"]

def comp(kind, src, out, sb):
    env = dict(os.environ); env["LD_LIBRARY_PATH"]=RUNLIB
    env["HOME"]=sb+"/home"; env["TMPDIR"]=sb+"/tmp"
    env.pop("FTLC_NOCACHE",None)
    if kind=="ftlc":
        env["FTLC_NOCACHE"]="1"; cmd=[FTLC]+FLAGS+[src,"-o",out]
    elif kind=="gcc":
        cmd=[GCC]+FLAGS+[src,"-o",out]
    else:
        cmd=[CLANG]+FLAGS+CLANG_INC+[src,"-o",out]+CLANG_LINK
    p=subprocess.run(cmd,capture_output=True,text=True,env=env,timeout=180)
    return p.returncode,p.stderr," ".join(cmd)

def runbin(path, cwd, sb):
    if not os.path.isfile(path) or not os.access(path,os.X_OK): return None,""
    env=dict(os.environ); env["LD_LIBRARY_PATH"]=RUNLIB
    env["HOME"]=sb+"/home"; env["TMPDIR"]=sb+"/tmp"
    try:
        p=subprocess.run([path],capture_output=True,env=env,cwd=cwd,timeout=60)
        return p.returncode,p.stdout.decode("utf-8","replace")
    except Exception as e:
        return None,"RUN-ERROR: %s"%e

def firsterr(stderr):
    for l in stderr.splitlines():
        if "error" in l.lower(): return l.strip()[:240]
    return stderr.strip().splitlines()[0][:240] if stderr.strip() else ""

def one(job):
    sb,slug,path=job
    res={}; cmdl=[]
    for kind in ("gcc","clang","ftlc"):
        rd=os.path.join(sb,slug,kind); os.makedirs(rd,exist_ok=True)
        out=os.path.join(rd,"out")
        rc,err,cmd=comp(kind,path,out,sb)
        rrc,rout=runbin(out,rd,sb)
        res[kind]=dict(cc=rc,err=err,run=rrc,out=rout)
        cmdl.append("%s  # cc=%d run=%s"%(cmd,rc,"n/a" if rrc is None else rrc))
    md5={k:(hashlib.md5(res[k]["out"].encode()).hexdigest()[:12] if res[k]["cc"]==0 and res[k]["run"]==0 else "-") for k in res}
    ok=[k for k in ("gcc","clang","ftlc") if res[k]["cc"]==0]
    same = (res["gcc"]["cc"]==0 and res["clang"]["cc"]==0 and res["ftlc"]["cc"]==0
            and res["gcc"]["run"]==0==res["clang"]["run"]==res["ftlc"]["run"]
            and md5["gcc"]==md5["clang"]==md5["ftlc"])
    return slug,res,cmdl,md5,same

def main():
    batchdir=sys.argv[1]
    slugs=sorted(d for d in os.listdir(batchdir) if os.path.isdir(os.path.join(batchdir,d)) and d[:2].isdigit())
    sb=tempfile.mkdtemp(prefix="ftlc-worker-",dir="/tmp")
    os.makedirs(sb+"/home",exist_ok=True); os.makedirs(sb+"/tmp",exist_ok=True)
    jobs=[(sb,s,"%s/%s/case.cpp"%(batchdir,s)) for s in slugs]
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
        results=list(ex.map(one,jobs))
    for slug,res,cmdl,md5,same in results:
        d=os.path.join(batchdir,slug)
        lines=["# %s - three-way -std=c++11 -O0"%slug,"","## case.cpp"]
        for k in ("gcc","clang","ftlc"):
            r=res[k]
            lines.append("%-5s cc=%d run=%s same_out=%s stdout=%r md5=%s"%(
                k,r["cc"],"n/a" if r["run"] is None else r["run"],str(same).lower(),
                r["out"][:400],md5[k]))
            if r["cc"]!=0: lines.append("      stderr[0]: %s"%firsterr(r["err"]))
            elif r["err"].strip():
                for ln in r["err"].splitlines():
                    if "warning" in ln.lower():
                        lines.append("      warnings[0]: %s"%ln.strip()[:200]); break
        lines.append("")
        open(os.path.join(d,"result.txt"),"w").write("\n".join(lines))
        head=["# three-way compile+run, -std=c++11 -O0; sandbox %s (created by mktemp -d /tmp/ftlc-worker-XXXXXX)"%sb]
        head+= ["# wrapper: python3 ../../run_batch.py <this batch dir>"]
        open(os.path.join(d,"cmd.txt"),"w").write("\n".join(head+cmdl)+"\n")
        print(slug, md5, "same=%s"%same, [(k,res[k]["cc"],res[k]["run"]) for k in ("gcc","clang","ftlc")])
    return sb

if __name__=="__main__":
    sb=main()
    print("sandbox:",sb)
