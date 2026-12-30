# 10-ranges-remove_copy — ranges::remove_copy / ranges::remove_copy_if — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::remove_copy / ranges::remove_copy_if`（C++20，P0896R4；[alg.remove]）
- **page**：cppreference `cpp/algorithm/ranges/remove_copy.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/remove_copy.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.remove]）
- **为什么引入**：非修改 copy 形式 remove_copy/remove_copy_if 返回 in_out_result；支持 predicate 与 projection。
- **用例**（`case.cpp`）：remove_copy 2（out 前进 3）、remove_copy_if <=2、源不变、projection（remove_copy 与 remove_copy_if 各一）、空区间返回两端。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | b5b015769b25 |
| clang 23.1.7 | 0 | 0 | b5b015769b25 |
| ftlc 0.5.5 | 0 | 0 | b5b015769b25 |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
