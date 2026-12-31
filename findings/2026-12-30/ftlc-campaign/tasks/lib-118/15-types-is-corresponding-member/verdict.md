# 15-types-is-corresponding-member - std::is_corresponding_member

**判定：支持**

- **feature**：std::is_corresponding_member（P0466R5 (C++20)）
- **page**：cppreference `en/cpp/types/is corresponding member.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is corresponding member.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b026324c6904 | `1\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | b026324c6904 | `1\n` |
- clang error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-118/15-types-is-corresponding-member/case.cpp:5:43: error: no member named 'is_corresponding_member' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 identical; clang 22.1.8 cc=1 因 __has_builtin(__builtin_is_corresponding_member)=0 致 gcc16 type_traits.h 按宏门省略（libstdc++16+clang 组合限制，非 ftlc 差异；同 lib-019/01）
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-118-ori8e859。
