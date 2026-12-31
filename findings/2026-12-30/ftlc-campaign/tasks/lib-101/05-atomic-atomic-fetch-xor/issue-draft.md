# issue draft — std::atomic_fetch_xor / _explicit (atomic/atomic fetch xor)

- batch: lib-101 row 5 ; std: -std=c++26 -O0
- gcc 16.2.0 cc=0 ; clang clang 23.1.7 (control) cc=124 ; ftlc 0.5.9 cc=0
- clang err: `TIMEOUT`
- gcc run=0 out='10 5 4\n'
- ftlc run=0 out='10 5 4\n'

repro: see repro_min.cpp / cmd.txt in this directory
