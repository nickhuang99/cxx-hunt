# 04-container-list-swap2 - std::swap(std::list)

**判定：支持**

- **feature**：std::swap(std::list)（N4861）
- **page**：cppreference `en/cpp/container/list/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/swap2.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 49c233714196 | `a=3 front=3 b=2 back=2\n` |
| clang | 0 | 0 | 49c233714196 | `a=3 front=3 b=2 back=2\n` |
| ftlc | 0 | 0 | 49c233714196 | `a=3 front=3 b=2 back=2\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
