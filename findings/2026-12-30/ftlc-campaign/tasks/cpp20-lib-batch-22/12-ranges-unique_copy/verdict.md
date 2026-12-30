# 12-ranges-unique_copy — ranges::unique_copy — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::unique_copy`（C++20，P0896R4；[alg.unique]）
- **page**：cppreference `cpp/algorithm/ranges/unique_copy.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/unique_copy.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.unique]）
- **为什么引入**：非修改 copy 形式 unique_copy 返回 in_out_result；形参顺序 (r, result, comp, proj)。
- **用例**（`case.cpp`）：相邻重复折叠（out 前进 4）、mod 10 谓词、projection（proj 第 4 参数）、源不变、iterator 对形式、空区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e7ef307afba3 |
| clang 23.1.7 | 0 | 0 | e7ef307afba3 |
| ftlc 0.5.5 | 0 | 0 | e7ef307afba3 |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
