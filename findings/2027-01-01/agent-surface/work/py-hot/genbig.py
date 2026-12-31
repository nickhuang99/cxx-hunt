import random
random.seed(7)
words=['alpha','beta','gamma','delta','eps','zeta','eta','theta','lambda','mu','nu','xi','omicron','pi','rho','sigma','tau']
levels=['INFO','WARN','ERROR','DEBUG']
with open('big.log','w') as f:
    for i in range(300000):
        ip=f"10.{(i>>8)&255}.{i&255}.{(i*7)&255}"
        lv=levels[i%4]; w=words[i%len(words)]; n=(i*2654435761)%100000
        f.write(f"2027-01-01T00:{i//60000:02d}:{(i//100)%60:02d}.{i%1000:03d}Z [{lv}] {ip} {w} id={n} path=/api/v2/items/{i%997}\n")
