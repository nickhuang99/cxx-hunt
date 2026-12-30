# 14-ranges-includes — ranges::includes — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::includes`（C++20，P0896R4；[alg.set.operations]）
- **page**：cppreference `cpp/algorithm/ranges/includes.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/includes.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.set.operations]）
- **为什么引入**：range 重载 includes(r1, r2, comp, proj1, proj2) 判断 r2 是否为 r1 的子多重集。
- **用例**（`case.cpp`）：真子集/假、空集（空含于空、非空含空 = 真；空包含非空 = 假）、greater 降序、同集。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3b30b898bd81 |
| clang 23.1.7 | 0 | 0 | 3b30b898bd81 |
| ftlc 0.5.5 | 0 | 0 | 3b30b898bd81 |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
