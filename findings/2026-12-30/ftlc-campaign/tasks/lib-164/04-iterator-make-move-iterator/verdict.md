# lib-164/04-iterator-make-move-iterator — std::make_move_iterator

**判定：支持**

- **feature**：std::make_move_iterator（C++11 (N3337)）
- **page**：cppreference `en/cpp/iterator/make move iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/make_move_iterator.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 024a6458191b | `n=2 a=alpha moved_from_empty=1\n` |
| clang | 0 | 0 | 024a6458191b | `n=2 a=alpha moved_from_empty=1\n` |
| ftlc | 0 | 0 | 024a6458191b | `n=2 a=alpha moved_from_empty=1\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=024a6458191b
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /home/nick/.gopi/sessions/01a2cbff-05a5-7de3-917a-a2ebe447bca8/sandbox
