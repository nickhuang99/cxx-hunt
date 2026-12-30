# 13-ranges-reverse — ranges::reverse — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::reverse`（C++20，P0896R4；[alg.reverse]）
- **page**：cppreference `cpp/algorithm/ranges/reverse.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/reverse.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.reverse]）
- **为什么引入**：range 重载 reverse 返回 borrowed_iterator_t；C++20 的 reverse **无 projection**，另有 iterator+sentinel 重载。
- **用例**（`case.cpp`）：奇数/偶数长度、iterator 对只反转前缀 0..3、std::string 非平凡拷贝元素（ADL swap）、空区间与单元素；probe_constexpr.cpp 在 constexpr 中串用 reverse/rotate/fill_n/replace/unique/is_partitioned（三方 4342 一致）；probe_list.cpp 在 std::list 上测 bidirectional 路径。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 8188c493a71e |
| clang 23.1.7 | 0 | 0 | 8188c493a71e |
| ftlc 0.5.5 | 0 | 0 | 8188c493a71e |

- **三方同输出**：true
- **探针**：
  - `probe_constexpr.cpp`: gcc cc=0 run=0 md5=0fc5b72e35f3 / clang cc=0 run=0 md5=0fc5b72e35f3 / ftlc cc=0 run=0 md5=0fc5b72e35f3 → 一致
  - `probe_list.cpp`: gcc cc=0 run=0 md5=7f42f43363f4 / clang cc=0 run=0 md5=7f42f43363f4 / ftlc cc=0 run=0 md5=7f42f43363f4 → 一致
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
