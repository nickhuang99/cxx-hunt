# issue draft — std::atomic<T>::fetch_max (atomic/atomic/fetch max)

- batch: lib-101 row 14 ; std: -std=c++26 -O0
- gcc 16.2.0 cc=124 ; clang clang 23.1.7 (control) cc=124 ; ftlc 0.5.9 cc=0
- gcc err: `TIMEOUT`
- clang err: `TIMEOUT`
- ftlc run=0 out='5 12\n'

repro: see repro_min.cpp / cmd.txt in this directory
