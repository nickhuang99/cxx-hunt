# 16-numeric-constants - std::numbers::pi / e / pi_v / sqrt2 / ln2 / phi / log10e / log2e

**判定：支持**

- **feature**：std::numbers::pi / e / pi_v / sqrt2 / ln2 / phi / log10e / log2e（P0631R8）
- **page**：cppreference `en/cpp/numeric/constants.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/constants.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6adc8b816ec5 | `1 1 1.414214 0.693147\n1.618034 0.434294 3.141593\n` |
| clang | 0 | 0 | 6adc8b816ec5 | `1 1 1.414214 0.693147\n1.618034 0.434294 3.141593\n` |
| ftlc | 0 | 0 | 6adc8b816ec5 | `1 1 1.414214 0.693147\n1.618034 0.434294 3.141593\n` |
- **三方同输出**：true
- **备注**：double constants + variable template pi_v<float>; static_assert on log2e
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
