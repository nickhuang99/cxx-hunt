# lib-110/18-container-flat-map-flat-map — std::flat_map::flat_map

**判定：支持**

- **feature**：std::flat_map::flat_map（P0429R9 (C++23)）
- **page**：cppreference `en/cpp/container/flat map/flat map.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat map/flat map.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 63cb802e252b | `1 10\n` |
| clang | 0 | 0 | 63cb802e252b | `1 10\n` |
| ftlc | 0 | 0 | 63cb802e252b | `1 10\n` |
- **三方同输出**：true
- **备注**：三方同编译同运行 rc=0 stdout md5=63cb802e252b
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
