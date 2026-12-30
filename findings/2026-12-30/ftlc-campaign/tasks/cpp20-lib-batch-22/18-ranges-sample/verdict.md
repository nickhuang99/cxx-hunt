# 18-ranges-sample — ranges::sample — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::sample`（C++20，P0896R4；[alg.random.sample]）
- **page**：cppreference `cpp/algorithm/ranges/sample.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/sample.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.random.sample]）
- **为什么引入**：ranges::sample 从 range 均匀无放回抽 N 个元素写入输出迭代器并返回它。标准只固定不变量（cppreference Notes：可实现为 selection sampling 或 reservoir sampling），故种子精确值单列 probe_seeded.cpp。
- **用例**（`case.cpp`）：case.cpp：n=4<N 时恰 4 个互异元素且都在总体内、n=0 输出不动返回起点、n>=N 复制全集、空总体不写、iterator 形式；probe_seeded.cpp：mt19937(42) 的精确抽样；probe_input_range.cpp：std::list（forward-only）+ back_insert_iterator。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 299399460453 |
| clang 23.1.7 | 0 | 0 | 299399460453 |
| ftlc 0.5.5 | 0 | 0 | 299399460453 |

- **三方同输出**：true
- **探针**：
  - `probe_input_range.cpp`: gcc cc=0 run=0 md5=7613ba26ee77 / clang cc=0 run=0 md5=7613ba26ee77 / ftlc cc=0 run=0 md5=7613ba26ee77 → 一致
  - `probe_seeded.cpp`: gcc cc=0 run=0 md5=87c1bb06c84c / clang cc=0 run=0 md5=87c1bb06c84c / ftlc cc=0 run=0 md5=437d18074a49 → DIFF（见备注）
- **备注**：probe_seeded.cpp：gcc=clang `0 3 6 9`（md5 87c1bb06c84c）vs ftlc `0 3 7 8`（md5 437d18074a49）—— **ftlc 文档化差异** `docs/differences.md:73`；主用例只验规范不变量（selection vs reservoir sampling 均可）→ **不判 DIFF、不新开 issue**（GitHub 查重：`repo:rysana-os/ftlc sample seeded` total=0）。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
