# 01-types-is-corresponding-member - std::is_corresponding_member

**判定：支持**

- **feature**：std::is_corresponding_member（P0466R5）
- **page**：cppreference `en/cpp/types/is corresponding member.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is corresponding member.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 107a917435eb | `same_order=1 swapped=0\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 107a917435eb | `same_order=1 swapped=0\n` |
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-137/01-types-is-corresponding-member/case.cpp:8:19: error: no member named 'is_corresponding_member' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 identical; clang cc=1 because libstdc++16 type_traits.h gates is_corresponding_member on __has_builtin(__builtin_is_corresponding_member) which clang lacks (clang toolchain limitation, not an ftlc difference; same as lib-016 precedent)
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
