import subprocess, time, sys
t0=time.perf_counter()
for _ in range(100):
    subprocess.run(['./analyze_cpp','small.log'], stdout=subprocess.DEVNULL, check=True)
t1=time.perf_counter()
print(f"100 subprocess.run(analyze_cpp small.log): {(t1-t0)*1000/100:.2f} ms each")
t0=time.perf_counter()
for _ in range(100):
    subprocess.run(['true'])
t1=time.perf_counter()
print(f"100 subprocess.run(true): {(t1-t0)*1000/100:.2f} ms each")
