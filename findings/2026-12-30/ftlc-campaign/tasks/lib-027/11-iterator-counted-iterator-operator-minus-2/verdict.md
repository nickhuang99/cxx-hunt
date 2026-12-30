# 11-iterator-counted-iterator-operator-minus-2 - std::counted_iterator operator-2 (default_sentinel, large count)

**判定：DIFF**

- **feature**：std::counted_iterator operator-2 (default_sentinel, large count)（P0896R4）
- **page**：cppreference `en/cpp/iterator/counted iterator/operator-2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/counted iterator/operator-2.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ee2db16e864e | `d1=-4 d2=4\n` |
| clang | 0 | 0 | ee2db16e864e | `d1=-4 d2=4\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6469-7746-a0cb-a3e46abf8b2c/findings/2026-12-30/ftlc-campaign/tasks/lib-027/11-iterator-counted-iterator-operator-minus-2/case.cpp:6:18: error: constexpr variable 'd1' must be initialized by a constant expressi`
- **三方同输出**：false
- **DIFF 取证**：`repro_min.cpp`（= case.cpp，无 printf 版即最小复现）· `dedup-search.txt`（GitHub search API 4 条查询 0 命中 + 1274 条 issue 本地快照关键字扫描）· `issue-draft.md`（NEW candidate，HP 复核后再提）
- **根因**：ftlc 把 `constexpr std::counted_iterator` 对象在它自己的 constexpr 成员（`count()`/`base()`/`operator*`/`operator-(default_sentinel)`）里读成「value is not known at compile time」；gcc/clang 均接受。cppreference `operator-2` 页 Example 本身即 constexpr+static_assert。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
