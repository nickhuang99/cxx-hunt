# lib-110/09-algorithm-iota — std::iota

**判定：支持**

- **feature**：std::iota（N/A）
- **page**：cppreference `en/cpp/algorithm/iota.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/iota.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9a70b3905251 | `-2 2 5\n10 13 4\n1000000000000 1000000000002\n` |
| clang | 0 | 0 | 9a70b3905251 | `-2 2 5\n10 13 4\n1000000000000 1000000000002\n` |
| ftlc | 0 | 0 | 9a70b3905251 | `-2 2 5\n10 13 4\n1000000000000 1000000000002\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=9a70b3905251
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
