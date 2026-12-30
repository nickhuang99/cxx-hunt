# 09-ranges-drop-while-view - std::ranges::drop_while_view

**判定：支持**

- **feature**：std::ranges::drop_while_view（P0896R4）
- **page**：cppreference `en/cpp/ranges/drop_while_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/drop_while_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 87dd86261db1 | `3 8 5\n` |
| clang | 0 | 0 | 87dd86261db1 | `3 8 5\n` |
| ftlc | 0 | 0 | 87dd86261db1 | `3 8 5\n` |
- **三方同输出**：true
- **备注**：drop_while drops leading <3 only; subsequent 1,2 kept; base()
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
