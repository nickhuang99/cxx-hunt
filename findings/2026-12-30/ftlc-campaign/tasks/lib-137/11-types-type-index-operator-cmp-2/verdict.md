# 11-types-type-index-operator-cmp-2 - std::type_index relational operators (second page)

**判定：支持**

- **feature**：std::type_index relational operators (second page)（C++11）
- **page**：cppreference `en/cpp/types/type index/operator cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type index/operator cmp.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 92f7e7f46aab | `ne=1 lt=0 gt=1 le_self=1 ge_self=1\n` |
| clang | 0 | 0 | 92f7e7f46aab | `ne=1 lt=0 gt=1 le_self=1 ge_self=1\n` |
| ftlc | 0 | 0 | 92f7e7f46aab | `ne=1 lt=0 gt=1 le_self=1 ge_self=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
