# 07-numeric-complex-operator - std::complex::operator=

**判定：支持**

- **feature**：std::complex::operator=（C++11）
- **page**：cppreference `en/cpp/numeric/complex/operator=.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/operator=.html`
- **标准**：-std=c++14

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 869c7ba83bb3 | `5.0 0.0\n7.0 8.0\n` |
| clang | 0 | 0 | 869c7ba83bb3 | `5.0 0.0\n7.0 8.0\n` |
| ftlc | 0 | 0 | 869c7ba83bb3 | `5.0 0.0\n7.0 8.0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
