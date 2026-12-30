# pq-formatter — 判定: DIFF

**特性**：formatter<std::priority_queue> (P2286R8) | **page**：`container/priority queue/formatter`
**为什么引入**：std::formatter<priority_queue> formats the underlying container as a range.
**引用**：cppreference 本地镜像 `en/cpp/container/priority_queue/formatter.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2286R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1344a55e709feaf853ef00edb72b680d | `[[3, 1, 2]]~[ 1,  3]~` |
| clang 23.1.7 | 0 | 0 | 1344a55e709feaf853ef00edb72b680d | `[[3, 1, 2]]~[ 1,  3]~` |
| ftlc 0.5.5 | 1 | NR | none | `` |
- ftlc_err: `case.cpp:9:25: error: incomplete type 'std::tuple_size<std::priority_queue<int, std::vector<int>, std::greater<int>>>'`

## 判定依据（DIFF）
- ftlc 缺 `formatter<std::priority_queue>` 特化（P2286R8 [priqueue.formatter]）：gcc/clang cc=0 输出 `[3, 1, 2]` / `[ 1,  3]`；ftlc cc=1 `error: incomplete type 'std::tuple_size<std::priority_queue<int, std::vector<int>, std::greater<int>>>'`（fallback 到主模板 formatter 的 tuple 路径）。**known #1400**（2026-12-30 HP 已提：container adaptors formatter missing），no new issue。
- 最小复现 / 查重 / issue-draft: 同目录 min.cpp, dedup-search.txt, issue-draft.md

