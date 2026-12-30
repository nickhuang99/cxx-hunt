# 03-header-source-location - header/source_location

**判定：支持**

- **feature**：header/source_location（P1208R6）
- **page**：cppreference `en/cpp/header/source_location.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/source_location.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | aed336001132 | `line=7 colpos=1 file_ok=0\nfn_ok=1\ncur_line=12 colpos=1\ndefault=0 0 file_empty=1\ntraits=1 1\ncopy=7\n` |
| clang | 0 | 0 | aed336001132 | `line=7 colpos=1 file_ok=0\nfn_ok=1\ncur_line=12 colpos=1\ndefault=0 0 file_empty=1\ntraits=1 1\ncopy=7\n` |
| ftlc | 0 | 0 | aed336001132 | `line=7 colpos=1 file_ok=0\nfn_ok=1\ncur_line=12 colpos=1\ndefault=0 0 file_empty=1\ntraits=1 1\ncopy=7\n` |
- **三方同输出**：true
- **备注**：<source_location>: current() line/file/function_name, defaulted-param default arg propagates caller location, default-constructed line/column=0, nothrow-default-constructible, trivially copyable.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
