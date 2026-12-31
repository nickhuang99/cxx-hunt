# 03-types-is-pointer-interconvertible-base-of - std::is_pointer_interconvertible_base_of

**判定：支持**

- **feature**：std::is_pointer_interconvertible_base_of（P0466R5）
- **page**：cppreference `en/cpp/types/is pointer interconvertible base of.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is pointer interconvertible base of.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | edcc2e40eab8 | `BD=0 BE=0 intInt=0\n` |
| clang | 0 | 0 | edcc2e40eab8 | `BD=0 BE=0 intInt=0\n` |
| ftlc | 0 | 0 | edcc2e40eab8 | `BD=0 BE=0 intInt=0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
