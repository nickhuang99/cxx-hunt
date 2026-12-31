# 11-algorithm-equal - std::equal

**判定：DIFF**

- **feature**：std::equal（N3337）
- **page**：cppreference `en/cpp/algorithm/equal.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/equal.html`
- **标准**：-std=c++11

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 1f55579cdd94 | `eq=1 ne=0 range=1\n` |
- gcc error: `/mnt/sda1/gccdev/install/include/c++/16.2.0/bits/stl_algobase.h:1633:32: error: no match for call to '(__gnu_cxx::__normal_iterator<int*, std::vector<int> >) (int&, int&)'`
- clang error: `/mnt/sda1/gccdev/install/include/c++/16.2.0/bits/stl_algobase.h:1633:12: error: type '__gnu_cxx::__normal_iterator<int *, std::vector<int>>' does not provide a call operator`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
