# 11-ranges-helper-items-movable-box - std::ranges Helper items: movable-box (copyable-box until C++23)

**判定：支持**

- **feature**：std::ranges Helper items: movable-box (copyable-box until C++23)（N/A (C++23 exposition-only helper)）
- **page**：cppreference `en/cpp/ranges/copyable_wrapper.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/copyable_wrapper.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fa84f696e31d | `36\n` |
| clang | 0 | 0 | fa84f696e31d | `36\n` |
| ftlc | 0 | 0 | fa84f696e31d | `36\n` |
- **三方同输出**：true
- **备注**：C++23 movable-box relaxes copyable-box to move-only invocable objects stored by adaptors (views::transform with move-only callable)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
