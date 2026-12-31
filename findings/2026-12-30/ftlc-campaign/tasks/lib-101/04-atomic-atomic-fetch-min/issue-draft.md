# issue draft — std::atomic_fetch_min / atomic_fetch_min_explicit (atomic/atomic fetch min)

- batch: lib-101 row 4 ; std: -std=c++26 -O0
- gcc 16.2.0 cc=0 ; clang clang 23.1.7 (control) cc=124 ; ftlc 0.5.9 cc=1
- clang err: `TIMEOUT`
- ftlc err: `/home/nick/workspace/01a2cb71-7dd3-72ba-82e8-7a1abd59fe3d/findings/2026-12-30/ftlc-campaign/tasks/lib-101/04-atomic-atomic-fetch-min/case.cpp:4:11: error: use of undeclared identifier 'atomic_fetch_min'`
- gcc run=0 out='5 2 1\n'

repro: see repro_min.cpp / cmd.txt in this directory
