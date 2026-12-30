# 08-shared-ptr-owner-equal-2 - std::owner_equal (distinct owners)

**判定：DIFF**

- **feature**：std::owner_equal (distinct owners)（P1901R2）
- **page**：cppreference `en/cpp/memory/shared_ptr/owner_equal.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/owner_equal.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 897316929176 | `0\n` |
| clang | 0 | 0 | 897316929176 | `0\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-009/08-shared-ptr-owner-equal-2/case.cpp:4:3: error: use of undeclared identifier 'owner_equal'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：NEW candidate（dedup 0 命中）→ 见 dedup-search.txt / issue-draft.md（HP 复核后决定是否提）
