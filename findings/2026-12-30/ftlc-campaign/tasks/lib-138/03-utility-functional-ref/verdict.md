# 03-utility-functional-ref - std::ref / std::cref

**判定：支持**

- **feature**：std::ref / std::cref（C++11）
- **page**：cppreference `en/cpp/utility/functional/ref.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/ref.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f86ba9603625 | `x=5\n` |
| clang | 0 | 0 | f86ba9603625 | `x=5\n` |
| ftlc | 0 | 0 | f86ba9603625 | `x=5\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
