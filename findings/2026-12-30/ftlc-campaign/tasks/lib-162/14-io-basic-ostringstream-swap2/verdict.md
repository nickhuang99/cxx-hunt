# lib-162/14-io-basic-ostringstream-swap2 — std::swap(std::basic ostringstream)

**判定：支持**

- **feature**：std::swap(std::basic ostringstream)（C++11 (N3337)）
- **page**：cppreference `en/cpp/io/basic ostringstream/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostringstream/swap2.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a6eeaf6235b9 | `a=%s b=%s\n` |
| clang | 0 | 0 | a6eeaf6235b9 | `a=%s b=%s\n` |
| ftlc | 0 | 0 | a6eeaf6235b9 | `a=%s b=%s\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=a6eeaf6235b9
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /home/nick/.gopi/sessions/01a2cbff-05a5-7de3-917a-a2ebe447bca8/sandbox
