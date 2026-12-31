# lib-102/11-chrono-time-point-common-type — std::chrono::time_point (common_type)

**判定：支持**

- **feature**：std::chrono::time_point (common_type)（P2592R3）
- **page**：cppreference `en/cpp/chrono/time point/common type.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time point/common type.html`（镜像缺该页）
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b026324c6904 | `1\n` |
| clang | 0 | 0 | b026324c6904 | `1\n` |
| ftlc | 0 | 0 | b026324c6904 | `1\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=b026324c6904
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
