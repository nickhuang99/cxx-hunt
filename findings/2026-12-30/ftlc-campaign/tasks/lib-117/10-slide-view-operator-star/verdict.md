# 10-slide-view-operator-star - slide_view::iterator::operator*

**判定：支持**

- **feature**：slide_view::iterator::operator*（P2443R1 (C++23)）
- **page**：cppreference `en/cpp/ranges/slide view/iterator/operator_star_.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/slide view/iterator/operator_star_.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 73305e5a04a5 | `2 1 2\n` |
| clang | 0 | 0 | 73305e5a04a5 | `2 1 2\n` |
| ftlc | 0 | 0 | 73305e5a04a5 | `2 1 2\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-117-vzdrud27。
