# 06-enumerate-view-sentinel-operator-cmp - enumerate_view::sentinel::operator==

**判定：DIFF**

- **feature**：enumerate_view::sentinel::operator==（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/sentinel/operator_cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/sentinel/operator_cmp.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0df09fa93f29 | `distinct=1 common=0 begin_eq=0 ne=1 eq_back=0\nat_end=1\n` |
| clang | 0 | 0 | 0df09fa93f29 | `distinct=1 common=0 begin_eq=0 ne=1 eq_back=0\nat_end=1\n` |
| ftlc | 0 | 0 | 4e395f9fde2b | `distinct=0 common=1 begin_eq=0 ne=1 eq_back=0\nat_end=1\n` |
- **三方同输出**：false
- **备注**：sentinel == iterator over a non-common base: values agree; ftlc models common_range=True vs gcc/clang False (known #1367 family, not reopened)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

## DIFF 材料
- 最小复现：`min/repro_enumerate_noncommon_base.cpp`
  - gcc/clang: cc=0 out `distinct=1 common=0`; ftlc: cc=0 out `distinct=0 common=1`
- 判定：**known #1367**（enumerate_view 假 common_range；同族 #833/#1368），不重开
- 查重：`dedup-search.txt`；`issue-draft.md` 为 known 记录
