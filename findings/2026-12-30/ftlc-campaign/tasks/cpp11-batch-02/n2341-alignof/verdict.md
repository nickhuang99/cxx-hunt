# n2341-alignof — alignof (N2341) — DIFF

**判定：DIFF**

- **规范/文档**：N2341；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/alignof.html`。
- **为什么引入**：C++03 只有 `__alignof__` 扩展；N2341 把 `alignof(类型)` 标准化，与 alignas 配套，可用于内存池/序列化布局/缓存行假设的编译期断言（`static_assert(alignof(T) <= N)`）。
- **正面用例**：`case.cpp` 覆盖 `alignof(int)`（sizeof=4）、struct 自然对齐（S=16/align=8）、alignas 覆盖（Aligned=32/align=32）、基本类型/指针/空类（alignof(Empty)=1）、数组与二维数组、`std::alignment_of<T>`。
  三方 cc=0，run rc=0，输出逐字节相同（md5 761fa29db1266561fc8a7a9ffdf07a1d）：`int=4 but_alignof=4` / `S=16 alignof(S)=8` / `Aligned=32 alignof(Aligned)=32` / `char=1 double=8 ptr=8 empty=1` / `arr=4 arr2d=1` / `alof=8,32,1`。
- **反例/边界**：
  - `ext_alignof_func.cpp`（`alignof(f)` 函数类型）三方 cc=1 拒 — 一致。
  - **DIFF**：`repro_alignof_void.cpp` — `alignof(void)`：gcc `invalid application of 'alignof' to a void type`（cc=1），clang `invalid application of 'alignof' to an incomplete type 'void'`（cc=1），**ftlc cc=0**，运行输出 `1`。
  - **DIFF**：`repro_alignof_incomplete.cpp` — 不完整类型 `struct S; alignof(S)`：gcc/clang cc=1，**ftlc cc=0**（run rc=1）。
  - 规范 `[expr.alignof]`：操作数须为完整对象类型且非函数类型；`[dcl.align]` 不得施加于不完整/void。
- **FTM**：无 `__cpp_alignof` 标准宏（cppreference feature_test 无此项）。
- **查重**：见 `dedup-search.txt`（`alignof incomplete` 0、`alignof void` 2 条无关、`alignof` 一次撞匿名限流）→ 无重复 issue；草案见 `issue-draft.md`。
- **判定：DIFF**（ftlc 接受 gcc=clang 拒绝的非法操作数 → 候选 bug）。
