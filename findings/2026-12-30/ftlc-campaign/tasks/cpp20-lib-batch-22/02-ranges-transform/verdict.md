# 02-ranges-transform — ranges::transform — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::transform`（C++20，P0896R4；[alg.transform]）
- **page**：cppreference `cpp/algorithm/ranges/transform.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/transform.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.transform]）
- **为什么引入**：range 重载 transform 返回 unary_transform_result / binary_transform_result（in_out_result / in_in_out_result），并支持 projection（projection 是最后一个形参，op 在它前面）。
- **用例**（`case.cpp`）：一元 transform（平方）、二元 transform（相加）、projection（&Box::v 在 op 之后）、in-place 输出到自身、空区间、返回结构里 in/out 两个迭代器都前进 3。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 986a9cf8912e |
| clang 23.1.7 | 0 | 0 | 986a9cf8912e |
| ftlc 0.5.5 | 0 | 0 | 986a9cf8912e |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
