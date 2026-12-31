# issue draft — std::inplace_vector (container/inplace vector)

- batch: lib-103 row 12 ; std: -std=c++26 -O0
- gcc 16.2.0 cc=124 ; clang clang 23.1.7 (control) cc=124 ; ftlc 0.5.9 cc=0
- gcc err: `TIMEOUT`
- clang err: `TIMEOUT`
- ftlc run=0 out='2 3 cde 0\n1\n'

repro: see repro_min.cpp / cmd.txt in this directory
