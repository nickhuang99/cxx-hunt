# 07-ranges-generate — ranges::generate — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::generate`（C++20，P0896R4；[alg.generate]）
- **page**：cppreference `cpp/algorithm/ranges/generate.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/generate.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.generate]）
- **为什么引入**：range 重载 generate 把 gen() 逐个赋给元素，返回 borrowed_iterator_t；gen 按值拷贝，外部状态不泄漏。
- **用例**（`case.cpp`）：有状态 lambda（引用外部计数）、按值 lambda（内部拷贝自增，外部 called 保持 0）、空区间不调用生成器、生成 0..4 序列；probe_backinserter.cpp 用 std::back_insert_iterator 测 remove_copy/unique_copy/reverse_copy/replace_copy/rotate_copy 的 output_iterator 形式。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 106badb4e630 |
| clang 23.1.7 | 0 | 0 | 106badb4e630 |
| ftlc 0.5.5 | 0 | 0 | 106badb4e630 |

- **三方同输出**：true
- **探针**：
  - `probe_backinserter.cpp`: gcc cc=0 run=0 md5=1a68c5916bbe / clang cc=0 run=0 md5=1a68c5916bbe / ftlc cc=0 run=0 md5=1a68c5916bbe → 一致
- **备注**：probe_backinserter.cpp 用 std::back_insert_iterator 验证 remove_copy/unique_copy/reverse_copy/replace_copy/rotate_copy 的 output_iterator 重载，三方一致。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
