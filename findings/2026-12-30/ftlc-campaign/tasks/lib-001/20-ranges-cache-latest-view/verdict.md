# 20-ranges-cache-latest-view - std::ranges::cache_latest_view (views::cache_latest)

**判定：DIFF**

- **feature**：std::ranges::cache_latest_view (views::cache_latest)（P3138R5）
- **page**：cppreference `en/cpp/ranges/cache_latest_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cache_latest_view.html`（页面不存在）
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | cb6b7f6552a0 | `s=6\n` |
| clang | 0 | 0 | cb6b7f6552a0 | `s=6\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-001/20-ranges-cache-latest-view/case.cpp:5:12: error: use of undeclared identifier 'views'`
- **三方同输出**：false
- **备注**：本地 cppreference 镜像无 ranges/cache_latest_view.html（页面不存在）；按 P3138R5 views::cache_latest 用例实测
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1354（C++26: std::ranges::cache_latest_view / views::cache_latest missing (P3138R5)）— 不重提，见 dedup-search.txt / issue-draft 不新建
