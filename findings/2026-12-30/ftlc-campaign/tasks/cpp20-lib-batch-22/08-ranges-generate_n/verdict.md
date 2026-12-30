# 08-ranges-generate_n — ranges::generate_n — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::generate_n`（C++20，P0896R4；[alg.generate]）
- **page**：cppreference `cpp/algorithm/ranges/generate_n.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/generate_n.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.generate]）
- **为什么引入**：generate_n 把 gen() 赋给前 n 个位置，返回越过最后赋值元素的迭代器；C++20 **只有 iterator 形式**（无 range 重载）。
- **用例**（`case.cpp`）：填前 3 个（n=3 计数同步）、从中段开始填 2 个（前缀不动）、n=0 生成器不被调用、按值 lambda 内部拷贝自增外部不变。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e8a9dd798f80 |
| clang 23.1.7 | 0 | 0 | e8a9dd798f80 |
| ftlc 0.5.5 | 0 | 0 | e8a9dd798f80 |

- **三方同输出**：true
- **探针**：
  - （无）
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
