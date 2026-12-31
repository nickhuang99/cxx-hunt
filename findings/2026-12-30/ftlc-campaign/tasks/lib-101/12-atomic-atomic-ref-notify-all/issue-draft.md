# issue draft — std::atomic_ref<T>::notify_all (atomic/atomic ref/notify all)

- batch: lib-101 row 12 ; std: -std=c++26 -O0
- gcc 16.2.0 cc=0 ; clang clang 23.1.7 (control) cc=124 ; ftlc 0.5.9 cc=0
- clang err: `TIMEOUT`
- gcc run=0 out='1\n'
- ftlc run=0 out='1\n'

repro: see repro_min.cpp / cmd.txt in this directory
