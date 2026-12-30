# 09-ranges-remove — ranges::remove / ranges::remove_if — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::remove / ranges::remove_if`（C++20，P0896R4；[alg.remove]）
- **page**：cppreference `cpp/algorithm/ranges/remove.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/remove.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.remove]）
- **为什么引入**：range 重载 remove/remove_if 返回子区间 [new_end, old_end)，调用方以其 erase() 尾巴；支持 projection（只用于比较）。
- **用例**（`case.cpp`）：remove 3（size=2，保留 1,2,4）、remove_if 偶数（size=3）、目标不存在（size=0 且 begin==end）、projection 两次 remove/remove_if、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径 + 实际 erase 子区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c9555d6cbb87 |
| clang 23.1.7 | 0 | 0 | c9555d6cbb87 |
| ftlc 0.5.5 | 0 | 0 | c9555d6cbb87 |

- **三方同输出**：true
- **探针**：
  - `probe_list.cpp`: gcc cc=0 run=0 md5=74307c7b1f38 / clang cc=0 run=0 md5=74307c7b1f38 / ftlc cc=0 run=0 md5=74307c7b1f38 → 一致
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
