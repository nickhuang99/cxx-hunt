# 12-ranges-from-range-tag - std::ranges (Range conversions): std::from_range_t / std::from_range

**判定：支持**

- **feature**：std::ranges (Range conversions): std::from_range_t / std::from_range（P1206R7）
- **page**：cppreference `en/cpp/ranges/from_range.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/from_range.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b22187e87e18 | `3 3 3 1\n` |
| clang | 0 | 0 | b22187e87e18 | `3 3 3 1\n` |
| ftlc | 0 | 0 | b22187e87e18 | `3 3 3 1\n` |
- **三方同输出**：true
- **备注**：from_range_t disambiguation tag + inline constexpr from_range used by container range constructors
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
