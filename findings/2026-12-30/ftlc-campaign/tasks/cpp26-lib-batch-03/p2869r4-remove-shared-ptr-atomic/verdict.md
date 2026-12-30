# p2869r4-remove-shared-ptr-atomic — Removing deprecated std::shared_ptr Atomic Access APIs

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/atomic.html; ISO [util.smartptr.atomic.shared] removal
- **为什么引入**：the free atomic_load/atomic_store/atomic_exchange on shared_ptr* are removed in C++26 (atomic<shared_ptr<T>> from P0718R2 replaces them).
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp (positive, atomic<shared_ptr<int>> load): gcc=0 ftlc=0 identical md5 fdb1192d5447c2095c028daa3ea73382 (1 3); clang23-libstdc++11 cc=1 (no atomic<shared_ptr> in libstdc++-11), clang16h cc=0 identical. neg_removed.cpp (std::atomic_load(&sp)): ALL 3 cc=0 and run (ftlc threads.hpp:187 still declares atomic_load(const shared_ptr<T>*)!); gcc16/clang16h also still accept.
- **备注**：支持 with note: the positive P0718R2 path is 3-way identical; the P2869R4 *removal* is not enforced by any of the three at -std=c++26 (gcc 16.2 libstdc++ and ftlc both still provide atomic_load(shared_ptr*) in threads.hpp:187) → same behaviour gcc=ftlc, no DIFF, no issue.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
