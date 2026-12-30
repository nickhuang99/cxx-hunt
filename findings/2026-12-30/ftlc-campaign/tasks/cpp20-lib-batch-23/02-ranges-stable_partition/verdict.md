# 02-ranges-stable_partition — ranges::stable_partition — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::stable_partition`（C++20，P0896R4；[alg.partitions]）
- **page**：cppreference `cpp/algorithm/ranges/stable_partition.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/stable_partition.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.partitions]）
- **为什么引入**：range 重载 stable_partition 返回 [partition_point, end) 子区间；forward_range 即可，保持组内相对次序。
- **用例**（`case.cpp`）：稳定的 <=2 分区（b1,c2,e1,a3,d4 次序保持）、iterator 对形式奇偶分区、空区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e55accba28ad |
| clang 23.1.7 | 0 | 0 | e55accba28ad |
| ftlc 0.5.5 | 0 | 0 | e55accba28ad |

- **三方同输出**：true
- **备注**：主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
