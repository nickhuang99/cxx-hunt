# 16-types-result-of - std::result_of

**判定：DIFF**

- **feature**：std::result_of（N3462）
- **page**：cppreference `en/cpp/types/result of.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/result of.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b19cc9629843 | `f=1 F=1\n` |
| clang | -1 | None | - | `` |
| ftlc | 0 | 0 | b19cc9629843 | `f=1 F=1\n` |
- clang error: `Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++17', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
