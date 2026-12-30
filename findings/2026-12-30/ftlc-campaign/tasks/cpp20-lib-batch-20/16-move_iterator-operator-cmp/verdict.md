# 16-move_iterator-operator-cmp — operator==,!=,<,<=,>,>=,<=> (std::move_iterator) — `-std=c++20 -O0`

**判定：支持**

- **feature**：operator==,!=,<,<=,>,>=,<=> (std::move_iterator)（C++20 行）
- **page**：cppreference `cpp/iterator/move_iterator/operator_cmp`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/move_iterator/operator_cmp.html）；规范/提案：P0896R4 C++20
- **为什么引入**：C++20 用 <=> 替换关系运算符并保留 ==/!=；要求底层迭代器同型可比较。
- **用例**（`case.cpp`）：穿透性用法 + 边界/反例，三方输出逐字节 md5 比对。
- **实测**：
```
-- 16-move_iterator-operator-cmp-case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   ftlc  run_rc=0 md5=820398de3145921878b7c0b26b8e7870 out=eq=truefalse|ord=1011|sp_cmp=truetruetrue|self=true|base=truefalse|~
   gcc   run_rc=0 md5=820398de3145921878b7c0b26b8e7870 out=eq=truefalse|ord=1011|sp_cmp=truetruetrue|self=true|base=truefalse|~
   clang run_rc=0 md5=820398de3145921878b7c0b26b8e7870 out=eq=truefalse|ord=1011|sp_cmp=truetruetrue|self=true|base=truefalse|~
-- 16-move_iterator-operator-cmp-neg_case : gcc_cc=1 clang_cc=1 ftlc_cc=1
   ftlc  log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/16-move_iterator-operator-cmp/neg_case.cpp:10:15: error: invalid operands 'std::move_iterator<int*>' and 'std::move_iterato
   gcc   log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/16-move_iterator-operator-cmp/neg_case.cpp:10:15: error: no match for 'operator==' (operand types are 'std::move_iterator<_
   clang log[0]=/home/nick/workspace/01a2c644-66ae-7548-a9d1-8f244f084cd1/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-20/16-move_iterator-operator-cmp/neg_case.cpp:10:15: error: invalid operands to binary expression ('move_iterator<__gnu_cxx::_
```
- **依据/备注**：case.cpp 测 ==/!=、< <= > 经 <=> 重写、strong_ordering、自比较、不同底层迭代器必须不可比较（负向）。三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L（值旧，属 known #701 类，不重报）；`__cpp_lib_atomic_shared_ptr`/`__cpp_lib_ssize`/`__cpp_lib_polymorphic_allocator`/`__cpp_lib_to_address` 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; uname -sr: Linux 5.15.0-185-generic ; -std=c++20 -O0
