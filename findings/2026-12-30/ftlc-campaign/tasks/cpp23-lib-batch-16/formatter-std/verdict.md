# formatter-std — 判定: DIFF

**特性**：std::formatter / std::formattable (priority_queue) (P2286R8) | **page**：`container/priority queue/formatter`
**为什么引入**：formattable_v<std::priority_queue<T,C>,char> must be true when formatter is specialized.
**引用**：cppreference 本地镜像 `en/cpp/container/priority_queue/formatter.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2286R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 46ea0d2f974535786c4742fbaabac927 | `formattable=1 dflt=1~` |
| clang 23.1.7 | 0 | 0 | 46ea0d2f974535786c4742fbaabac927 | `formattable=1 dflt=1~` |
| ftlc 0.5.5 | 0 | 0 | 07b77e7f22cae6643fae63d31fef0f48 | `formattable=0 dflt=1~` |

## 判定依据（DIFF）
- std::formattable<std::priority_queue<int>,char> ftlc=0，gcc/clang=1（同一根因：#1400，缺 formatter 对 container adaptor 的特化）。is_default_constructible_v<std::formatter<...>> 三方都是 1（known #334 范围，非本条新增）。**known #1400**, no new issue.
- 最小复现 / 查重 / issue-draft: 同目录 min.cpp, dedup-search.txt, issue-draft.md

