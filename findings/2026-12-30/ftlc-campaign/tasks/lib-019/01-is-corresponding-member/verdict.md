# 01-is-corresponding-member - std::is_corresponding_member

**判定：支持**

- **feature**：std::is_corresponding_member（P0466R5）
- **page**：cppreference `en/cpp/types/is_corresponding_member.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_corresponding_member.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4483383493ea | `1 1 1 0\n1 0\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 4483383493ea | `1 1 1 0\n1 0\n` |
- clang error: `/home/nick/workspace/01a2c6a1-696f-7d50-9465-aca82df638bb/findings/2026-12-30/ftlc-campaign/tasks/lib-019/01-is-corresponding-member/case.cpp:8:15: error: no member named 'is_corresponding_member' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 identical out '1 1 1 0\n1 0'; clang 23.1.7 cc=1 because its __has_builtin(__builtin_is_corresponding_member)=0 so gcc16 type_traits.h __has_builtin guard omits it (libstdc++16 header + clang limitation, not a ftlc difference; ftlc also reports __has_builtin=0 yet provides the trait)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
