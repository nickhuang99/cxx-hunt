# 04-atomic-ref-fetch-min-const - std::atomic_ref<T>::fetch_min (second overload)

**判定：DIFF**

- **feature**：std::atomic_ref<T>::fetch_min (second overload)（P0493R5）
- **page**：cppreference `en/cpp/atomic/atomic_ref/fetch_min.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_ref/fetch_min.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fa7cf0e5f368 | `40 15\n` |
| clang | 0 | 0 | fa7cf0e5f368 | `40 15\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/04-atomic-ref-fetch-min-const/case.cpp:5:20: error: no member function named 'fetch_min' in 'std::atomic_ref<unsigned int>'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：NEW candidate（dedup 0 命中）→ 见 dedup-search.txt / issue-draft.md（HP 复核后决定是否提）
