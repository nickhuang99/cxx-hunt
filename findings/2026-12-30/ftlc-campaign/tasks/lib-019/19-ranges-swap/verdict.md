# 19-ranges-swap - std::ranges::swap (arrays, ADL swap, heterogeneous element swap, swappable concepts)

**判定：DIFF**

- **feature**：std::ranges::swap (arrays, ADL swap, heterogeneous element swap, swappable concepts)（P0896R4）
- **page**：cppreference `en/cpp/utility/ranges/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/ranges/swap.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 736727e9ae4c | `4 6 1 3\n4 6 1 3\n28 27\n` |
| clang | 0 | 0 | 736727e9ae4c | `4 6 1 3\n4 6 1 3\n28 27\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-696f-7d50-9465-aca82df638bb/findings/2026-12-30/ftlc-campaign/tasks/lib-019/19-ranges-swap/case.cpp:18:3: error: no matching function for call to '__ranges_swap(N::IntLike[3], int[3])'`
- **三方同输出**：false
- **备注**：NEW candidate -> issue-draft.md (dedup 0): ftlc rejects ranges::swap(IntLike[3], int[3]) ([range.swap]/4 heterogeneous array swap); single-element heterogeneous swap works; also fails at -std=c++20
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
