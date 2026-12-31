# 18-utility-any-any-cast - std::any_cast

**判定：支持**

- **feature**：std::any_cast（P0220R1）
- **page**：cppreference `en/cpp/utility/any/any cast.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any/any cast.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9505492f8c14 | `v=5 null=1\nbad_any_cast\n` |
| clang | 0 | 0 | 9505492f8c14 | `v=5 null=1\nbad_any_cast\n` |
| ftlc | 0 | 0 | 9505492f8c14 | `v=5 null=1\nbad_any_cast\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
