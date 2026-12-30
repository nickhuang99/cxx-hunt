# 17-ranges-shuffle — ranges::shuffle — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::shuffle`（C++20，P0896R4；[alg.random.shuffle]）
- **page**：cppreference `cpp/algorithm/ranges/shuffle.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/shuffle.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.random.shuffle]）
- **为什么引入**：range 重载 shuffle 取 uniform_random_bit_generator，返回 end 迭代器。标准**不规定** engine 抽取序列→排列的映射（cppreference Complexity: 恰好 (last-first)-1 次 swap），故主用例只验规范不变量；种子精确值单列 probe_seeded.cpp。
- **用例**（`case.cpp`）：case.cpp：结果是输入的排列且 end 返回、同种子同实现两次结果相同、结果确有移动、std::array、空/单元素不动；probe_seeded.cpp：mt19937(42) 的精确排列；probe_list.cpp：std::list 不满足 random_access → 三方一致 cc=1（概念拒绝，非崩溃）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c0f047b230e3 |
| clang 23.1.7 | 0 | 0 | c0f047b230e3 |
| ftlc 0.5.5 | 0 | 0 | c0f047b230e3 |

- **三方同输出**：true
- **探针**：
  - `probe_list.cpp`: gcc cc=1 run=n/a md5=- / clang cc=1 run=n/a md5=- / ftlc cc=1 run=n/a md5=- → 一致
  - `probe_seeded.cpp`: gcc cc=0 run=0 md5=4432460d0960 / clang cc=0 run=0 md5=4432460d0960 / ftlc cc=0 run=0 md5=5b39f3c75bce → DIFF（见备注）
- **备注**：probe_seeded.cpp：gcc=clang `2 7 8 1 6 5 4 3`（md5 4432460d0960）vs ftlc `5 2 4 8 1 7 6 3`（md5 5b39f3c75bce）—— **ftlc 文档化差异** `docs/differences.md:73`「Seeded <random> distributions, std::shuffle and std::sample print other values than GCC's … the engines (std::mt19937 …) match」；标准本身也不固定 engine→排列的映射，故**不判 DIFF、不新开 issue**（GitHub 查重：`repo:rysana-os/ftlc shuffle seeded` total=0，`shuffle sample difference` 仅 #1026 无关）。 另外 `probe_list.cpp` 三方一致 cc=1：std::list 不满足 `random_access_iterator/permutable` → 概念拒绝（正确行为）。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
