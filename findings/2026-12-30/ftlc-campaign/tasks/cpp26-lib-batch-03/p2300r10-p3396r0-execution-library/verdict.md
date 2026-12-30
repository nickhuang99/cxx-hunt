# p2300r10-p3396r0-execution-library — Execution library (senders/receivers, sync_wait)

**判定：ftlc-unsupported**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/execution.html (C++26 Execution support library); P2300R10, P3396R0
- **为什么引入**：senders/receivers model for async composition: just | then | sync_wait, structured concurrency replacing the old execution policies for new code.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: std::execution::just(42) | then(+1) | this_thread::sync_wait. gcc 16.2.0 cc=1 ('just is not a member of std::execution'); clang23 cc=1; clang16h cc=1; ftlc cc=1 ('use of undeclared identifier just'; ftlc's namespace execution in mdspan_flat.hpp:6 only has the execution POLICY classes seq/par/par_unseq/unseq). NOT implemented by any of the three.
- **备注**：none of the 3 implements P2300/P3396 at -std=c++26 → no ftlc-specific defect, no issue; labelled ftlc-unsupported. (ftlc's std::execution exists for C++17 parallel policies only, per mdspan_flat.hpp:6-14.)
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
