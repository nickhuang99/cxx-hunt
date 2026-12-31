# 01-experimental-simd-simd-mask - std::experimental::simd_mask (probe)

**判定：支持**

- **feature**：std::experimental::simd_mask (probe)（P0214R9）
- **page**：cppreference `en/cpp/experimental/simd/simd mask.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/experimental/simd/simd mask.html`
- **标准**：-std=c++14

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 3cdbb4e49ee0 | `simd=missing\n` |
| clang | 0 | 0 | 3cdbb4e49ee0 | `simd=missing\n` |
| ftlc | 0 | 0 | 3cdbb4e49ee0 | `simd=missing\n` |
- **三方同输出**：true
- **备注**：<experimental/simd> absent on all three; macro probe only
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
