import subprocess, time
# measure fork+exec of a static binary with more precision (loop 1000)
t0=time.perf_counter()
for _ in range(500):
    subprocess.run(['./analyze_cpp','small.log'], stdout=subprocess.DEVNULL)
t1=time.perf_counter()
print(f"subprocess analyze_cpp small.log: {(t1-t0)*1000/500:.3f} ms/call")
t0=time.perf_counter()
for _ in range(500): subprocess.run(['true'], stdout=subprocess.DEVNULL)
t1=time.perf_counter()
print(f"subprocess true: {(t1-t0)*1000/500:.3f} ms/call")
