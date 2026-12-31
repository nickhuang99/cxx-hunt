# 07-join-with-iterator - std::ranges::join_with_view<V,Pattern>::iterator

**判定：支持**

- **feature**：std::ranges::join_with_view<V,Pattern>::iterator（P2328R1 (C++23)）
- **page**：cppreference `en/cpp/ranges/join with view/iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join with view/iterator.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 5bb95ec5fe03 | `ab-cd\n` |
| clang | 0 | 0 | 5bb95ec5fe03 | `ab-cd\n` |
| ftlc | 0 | 0 | 5bb95ec5fe03 | `ab-cd\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-117-vzdrud27。
