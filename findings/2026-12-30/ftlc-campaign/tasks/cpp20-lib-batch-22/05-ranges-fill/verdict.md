# 05-ranges-fill — ranges::fill — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::fill`（C++20，P0896R4；[alg.fill]）
- **page**：cppreference `cpp/algorithm/ranges/fill.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/fill.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.fill]）
- **为什么引入**：range 重载 fill 取 (R&&, value) 返回 borrowed_iterator_t；C++20 的 fill **无 projection**（cppreference 签名只有 output_iterator 形式），另有 iterator+sentinel 重载。
- **用例**（`case.cpp`）：fill 整 vector、fill std::array、iterator+sentinel 只填前缀 2 个、空区间、可转换类型 double 2.5、结构体元素（整体赋值，无 projection）。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | b97c6f9bdc1e |
| clang 23.1.7 | 0 | 0 | b97c6f9bdc1e |
| ftlc 0.5.5 | 0 | 0 | b97c6f9bdc1e |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
