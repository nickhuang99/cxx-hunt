# 20-ranges-inplace_merge — ranges::inplace_merge — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::inplace_merge`（C++20，P0896R4；[alg.merge]）
- **page**：cppreference `cpp/algorithm/ranges/inplace_merge.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/inplace_merge.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.merge]）
- **为什么引入**：range 重载 inplace_merge(r, middle, comp, proj) 就地把相邻两有序段合并，返回 end；要求 bidirectional_range。
- **用例**（`case.cpp`）：两段各 3 合并（1,4,2,5 / 3,6 两段）、greater 降序、单元素、middle==begin/end 边界、空区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3513e6845fff |
| clang 23.1.7 | 0 | 0 | 3513e6845fff |
| ftlc 0.5.5 | 0 | 0 | 3513e6845fff |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
