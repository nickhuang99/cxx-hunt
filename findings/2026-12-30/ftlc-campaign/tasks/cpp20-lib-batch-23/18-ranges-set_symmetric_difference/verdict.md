# 18-ranges-set_symmetric_difference — ranges::set_symmetric_difference — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::set_symmetric_difference`（C++20，P0896R4；[alg.set.operations]）
- **page**：cppreference `cpp/algorithm/ranges/set_symmetric_difference.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/set_symmetric_difference.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.set.operations]）
- **为什么引入**：range 重载 set_symmetric_difference 返回 in_in_out_result；两路重数差。
- **用例**（`case.cpp`）：对称差 1,2,7,8、greater 降序、同集为空、与空集对称差=全集、重复键重数差。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 23a17872fb9f |
| clang 23.1.7 | 0 | 0 | 23a17872fb9f |
| ftlc 0.5.5 | 0 | 0 | 23a17872fb9f |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
