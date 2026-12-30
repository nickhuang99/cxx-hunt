# 20-types-is-unbounded-array - std::is_unbounded_array / std::is_unbounded_array_v

**判定：支持**

- **feature**：std::is_unbounded_array / std::is_unbounded_array_v（P1357R1）
- **page**：cppreference `en/cpp/types/is_unbounded_array.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_unbounded_array.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c24d078bc06b | `110001\n1 0 0 0 12\n2 1 1\n` |
| clang | 0 | 0 | c24d078bc06b | `110001\n1 0 0 0 12\n2 1 1\n` |
| ftlc | 0 | 0 | c24d078bc06b | `110001\n1 0 0 0 12\n2 1 1\n` |
- **三方同输出**：true
- **备注**：true only for T[] / cv T[] (incl. T[][N]); false for bounded, pointer, reference, void; FTM __cpp_lib_bounded_array_traits=201902L all 3
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
