# 06-ranges-partial_sort_copy — ranges::partial_sort_copy — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::partial_sort_copy`（C++20，P0896R4；[alg.sort]）
- **page**：cppreference `cpp/algorithm/ranges/partial_sort_copy.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/partial_sort_copy.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.sort]）
- **为什么引入**：partial_sort_copy 把源的前 k 个有序元素写入输出范围，返回 in_out_result{in, out}；C++20 无 projection。
- **用例**（`case.cpp`）：out 长度 3 < 源 5（写 1,2,3、out 前进 3、in 走到源尾）、greater、out 更大（只写 5 个尾部不动）、空 out、空源。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 76a46b940ec0 |
| clang 23.1.7 | 0 | 0 | 76a46b940ec0 |
| ftlc 0.5.5 | 0 | 0 | 76a46b940ec0 |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
