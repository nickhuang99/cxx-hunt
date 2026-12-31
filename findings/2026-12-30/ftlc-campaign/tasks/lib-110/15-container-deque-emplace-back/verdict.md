# lib-110/15-container-deque-emplace-back — deque::emplace_back

**判定：支持**

- **feature**：deque::emplace_back（N3337 23.3.3）
- **page**：cppreference `en/cpp/container/deque/emplace back.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/emplace back.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 26c8b58e0b16 | `5 1 aaa\n` |
| clang | 0 | 0 | 26c8b58e0b16 | `5 1 aaa\n` |
| ftlc | 0 | 0 | 26c8b58e0b16 | `5 1 aaa\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=26c8b58e0b16
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
