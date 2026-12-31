# 11-types-is-scoped-enum - std::is_scoped_enum

**判定：DIFF**

- **feature**：std::is_scoped_enum（P1038R1）
- **page**：cppreference `en/cpp/types/is scoped enum.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is scoped enum.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 8d1707107979 | `e=1 u=0 i=0\n` |
- gcc error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-143/11-types-is-scoped-enum/case.cpp:6:47: error: 'is_scoped_enum' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-143/11-types-is-scoped-enum/case.cpp:6:47: error: no member named 'is_scoped_enum' in namespace 'std'`
- **三方同输出**：false
- **备注**：ftlc accepts C++23 std::is_scoped_enum under -std=c++17 (gcc/clang reject) — newer-standard library leak family (known #1365/#1371/#1373/#1494; same entity as wave-1 lib-098/05)
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
