# p0493r5-atomic-min-max — Atomic maximum and minimum

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/fetch_max.html; ISO [atomics.types.float]/[atomics.types.int]
- **为什么引入**：atomic<T>::fetch_max/fetch_min (integer and floating-point atomic types) do an atomic RMW returning the previous value.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: fetch_max/fetch_min(int) incl. acq_rel/seq_cst, atomic<unsigned>, atomic<float>. gcc=0 ftlc=0 identical md5 4a7f1af1bb2d1e094948b802bfc006be (5 5 2 9 -4|10 20 5|1.5 2.5 0.5); clang23-libstdc++11 cc=1 (no fetch_max), clang16h cc=0 identical.
- **备注**：gcc==ftlc==clang16h identical. __cpp_lib_atomic_min_max missing ftlc vs 202403L gcc → known #701. NOTE: closed #328 already covered fetch_max/fetch_min missing in 0.4.25 — now implemented in 0.5.5.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
