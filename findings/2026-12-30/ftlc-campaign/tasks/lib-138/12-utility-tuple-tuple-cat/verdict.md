# 12-utility-tuple-tuple-cat - std::tuple_cat

**判定：支持**

- **feature**：std::tuple_cat（C++11）
- **page**：cppreference `en/cpp/utility/tuple/tuple cat.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/tuple cat.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6e5d6c59e1c2 | `size=3 a=1 b=2.5 c=c\n` |
| clang | 0 | 0 | 6e5d6c59e1c2 | `size=3 a=1 b=2.5 c=c\n` |
| ftlc | 0 | 0 | 6e5d6c59e1c2 | `size=3 a=1 b=2.5 c=c\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
