# 07-header-format - header/format

**判定：支持**

- **feature**：header/format（P0645R10）
- **page**：cppreference `en/cpp/header/format.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/format.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | add9c9e928c9 | `a=    hi|7   |  9  |00042|+3\nb=3.142 0xff 101 10 1.234500e+03\nto=12345 n=5\nton=6 out=123\nsize=10\nv=1 and two\npt=(3,4)\n` |
| clang | 0 | 0 | add9c9e928c9 | `a=    hi|7   |  9  |00042|+3\nb=3.142 0xff 101 10 1.234500e+03\nto=12345 n=5\nton=6 out=123\nsize=10\nv=1 and two\npt=(3,4)\n` |
| ftlc | 0 | 0 | add9c9e928c9 | `a=    hi|7   |  9  |00042|+3\nb=3.142 0xff 101 10 1.234500e+03\nto=12345 n=5\nton=6 out=123\nsize=10\nv=1 and two\npt=(3,4)\n` |
- **三方同输出**：true
- **备注**：<format>: format (align/fill/width/precision/showbase/fill-char types {:.3f} {:#x} {:b} {:o} {:e}), format_to, format_to_n, formatted_size, vformat/make_format_args, user formatter<Point>, format_error on invalid spec via vformat.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
