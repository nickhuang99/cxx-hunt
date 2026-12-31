# 04-types-is-pointer-interconvertible-with-class - std::is_pointer_interconvertible_with_class

**判定：支持**

- **feature**：std::is_pointer_interconvertible_with_class（P0466R5）
- **page**：cppreference `en/cpp/types/is pointer interconvertible with class.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is pointer interconvertible with class.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6e41795218f1 | `S::a=1 S::b=0 P::c=0\n` |
| clang | 1 | None | - | `` |
| ftlc | 0 | 0 | 6e41795218f1 | `S::a=1 S::b=0 P::c=0\n` |
- clang error: `/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-137/04-types-is-pointer-interconvertible-with-class/case.cpp:7:19: error: no member named 'is_pointer_interconvertible_with_class' in name`
- **三方同输出**：false
- **备注**：gcc==ftlc cc=0 run=0 identical; clang cc=1 because libstdc++16 type_traits.h gates is_pointer_interconvertible_with_class on __has_builtin(...) which clang lacks (clang toolchain limitation, not an ftlc difference)
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
