# 03-ranges-replace — ranges::replace / ranges::replace_if — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::replace / ranges::replace_if`（C++20，P0896R4；[alg.replace]）
- **page**：cppreference `cpp/algorithm/ranges/replace.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/replace.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.replace]）
- **为什么引入**：range 重载 replace/replace_if 带 projection；projection 只用于**与 old_value / pred 比较**，新值按 T2 赋给元素本身，返回 borrowed_iterator_t。
- **用例**（`case.cpp`）：replace 3→30、replace_if 谓词 >10→-1、目标值不存在、projection 取反参与比较（-3 匹配 3）、replace_if+projection（赋 S{7} 给元素）、iterator 对形式、空区间。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 05b9ef4a7061 |
| clang 23.1.7 | 0 | 0 | 05b9ef4a7061 |
| ftlc 0.5.5 | 0 | 0 | 05b9ef4a7061 |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
