# 01-ranges-partition_copy — ranges::partition_copy — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::partition_copy`（C++20，P0896R4；[alg.partitions]）
- **page**：cppreference `cpp/algorithm/ranges/partition_copy.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/partition_copy.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.partitions]）
- **为什么引入**：C++20 P0896R4 的 range 重载：partition_copy(R&&, O1, O2, Pred, Proj) 返回 in_out_out_result{in,out1,out2}；projection 只喂给谓词，被拷贝的元素类型不变（P→P）。
- **用例**（`case.cpp`）：偶/奇分流（3/3）、iterator+sentinel 形式 + projection &P::k（谓词看 .k，拷贝整个 P）、空区间（输出不动）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d7acaef8883b |
| clang 23.1.7 | 0 | 0 | d7acaef8883b |
| ftlc 0.5.5 | 0 | 0 | d7acaef8883b |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
