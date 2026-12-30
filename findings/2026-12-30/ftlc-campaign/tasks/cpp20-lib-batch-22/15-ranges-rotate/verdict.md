# 15-ranges-rotate — ranges::rotate — `-std=c++20 -O0`

**判定：支持**

- **feature**：`ranges::rotate`（C++20，P0896R4；[alg.rotate]）
- **page**：cppreference `cpp/algorithm/ranges/rotate.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/rotate.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[alg.rotate]）
- **为什么引入**：range 重载 rotate 左旋并返回描述旧首元素新位置的子区间；C++20 **无 projection**，另提供 iterator 形式。
- **用例**（`case.cpp`）：左旋 2（返回位置 3）、middle==begin / middle==end（均 no-op）、右旋 1（middle=end-1）、iterator 三参形式在长区间内旋转子区间、单元素与空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | b6b04e8cc180 |
| clang 23.1.7 | 0 | 0 | b6b04e8cc180 |
| ftlc 0.5.5 | 0 | 0 | b6b04e8cc180 |

- **三方同输出**：true
- **探针**：
  - `probe_list.cpp`: gcc cc=0 run=0 md5=4837228f8bbd / clang cc=0 run=0 md5=4837228f8bbd / ftlc cc=0 run=0 md5=4837228f8bbd → 一致
- **备注**：主用例三方一致，判支持。
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
