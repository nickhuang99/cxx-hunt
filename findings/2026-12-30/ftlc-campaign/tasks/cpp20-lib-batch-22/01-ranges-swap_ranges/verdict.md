# 01-ranges-swap_ranges — ranges::swap_ranges — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::swap_ranges`（C++20，P0896R4；[alg.swap]）
- **page**：cppreference `cpp/algorithm/ranges/swap_ranges.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/swap_ranges.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.swap]）
- **为什么引入**：C++20 P0896R4 为 <algorithm> 全套函数提供 range 重载，swap_ranges 返回 in_in_result（两个停止迭代器）。注意 C++20 的 swap_ranges **没有 projection 形参**（GCC 16.2.0 的 ranges_algo.h:930-966 也只接受 (r1,r2) 或 (i1,s1,i2,s2)）。
- **用例**（`case.cpp`）：不等长两 vector（只交换 min(n1,n2) 个、返回停止位置 n=3）、ADL swap 的自定义 Box、异类型 int/long（indirectly_swappable）、iterator+sentinel 子区间形式（返回 in1/in2 位置）、空区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 7b638e533066 |
| clang 23.1.7 | 0 | 0 | 7b638e533066 |
| ftlc 0.5.5 | 0 | 0 | 7b638e533066 |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
