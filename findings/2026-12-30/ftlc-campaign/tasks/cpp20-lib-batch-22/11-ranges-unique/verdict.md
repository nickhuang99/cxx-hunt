# 11-ranges-unique — ranges::unique — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::unique`（C++20，P0896R4；[alg.unique]）
- **page**：cppreference `cpp/algorithm/ranges/unique.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/unique.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.unique]）
- **为什么引入**：range 重载 unique 消除相邻等价、返回被删尾巴的子区间 [new_end, old_end)；形参顺序 (r, comp, proj)。
- **用例**（`case.cpp`）：相邻重复折叠（size=3）、自定义 comp（相等 mod 10）、已无重复（size=0 输入不变）、projection（comp 默认 equal_to，proj 是第 3 参数）、iterator 对形式、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 6bb5bb49f63f |
| clang 23.1.7 | 0 | 0 | 6bb5bb49f63f |
| ftlc 0.5.5 | 0 | 0 | 6bb5bb49f63f |

- **三方同输出**：true
- **探针**：
  - `probe_list.cpp`: gcc cc=0 run=0 md5=452ebc802f78 / clang cc=0 run=0 md5=452ebc802f78 / ftlc cc=0 run=0 md5=452ebc802f78 → 一致
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
