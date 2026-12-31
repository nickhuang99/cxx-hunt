# 15-types-remove-cvref - std::remove_cvref

**判定：DIFF**

- **feature**：std::remove_cvref（P0550R2）
- **page**：cppreference `en/cpp/types/remove cvref.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/remove cvref.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | f489b856c21c | `cr=1 v=1 r=1\n` |
- gcc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-143/15-types-remove-cvref/case.cpp:5:34: error: 'remove_cvref_t' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-143/15-types-remove-cvref/case.cpp:5:34: error: no template named 'remove_cvref_t' in namespace 'std'; did you mean '__remove_cvref_t'?`
- **三方同输出**：false
- **备注**：ftlc accepts C++20 std::remove_cvref_t under -std=c++17 (gcc/clang reject) — newer-standard library leak family (known #1610; same entity as wave-1 lib-098/13)
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
