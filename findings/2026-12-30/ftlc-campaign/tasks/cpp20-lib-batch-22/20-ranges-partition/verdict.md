# 20-ranges-partition — ranges::partition — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::partition`（C++20，P0896R4；[alg.partitions]）
- **page**：cppreference `cpp/algorithm/ranges/partition.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/partition.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.partitions]）
- **为什么引入**：range 重载 partition 带 projection，返回 [partition_point, end) 子区间（谓词为 false 的那些）；forward_range 即可（swap-based）。
- **用例**（`case.cpp`）：偶数在前（返回 size=3、计数 evens=3 验证分区定义）、谓词恒 true（size=0）、谓词恒 false（size=3 整区间）、projection、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 46eb93adb73c |
| clang 23.1.7 | 0 | 0 | 46eb93adb73c |
| ftlc 0.5.5 | 0 | 0 | 46eb93adb73c |

- **三方同输出**：true
- **探针**：
  - `probe_list.cpp`: gcc cc=0 run=0 md5=3aaef7cea91d / clang cc=0 run=0 md5=3aaef7cea91d / ftlc cc=0 run=0 md5=3aaef7cea91d → 一致
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
