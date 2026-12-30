# 07-enumerate-view-sentinel-operator-minus - enumerate_view::sentinel::operator-

**判定：DIFF**

- **feature**：enumerate_view::sentinel::operator-（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/sentinel/operator-.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/sentinel/operator-.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ae68d7f1f621 | `distinct=1 common=0 se-it=5 it-se=-5\nat2 d=3 idx=2\ndist=5\n` |
| clang | 0 | 0 | ae68d7f1f621 | `distinct=1 common=0 se-it=5 it-se=-5\nat2 d=3 idx=2\ndist=5\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6952-7905-9679-b552ac8a1b9c/findings/2026-12-30/ftlc-campaign/tasks/lib-018/07-enumerate-view-sentinel-operator-minus/case.cpp:50:50: error: invalid operands '__enumerate_it<__ftl_common_it<NCR::It, NCR::Se, tr`
- **三方同输出**：false
- **备注**：se-it / it-se distances on a sized non-common base; values agree; ftlc common_range=True vs gcc/clang False (known #1367 family, not reopened)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

## DIFF 材料
- 最小复现：`min/repro_enumerate_sentinel_minus.cpp`
  - gcc/clang: cc=0 out `se-it=5 it-se=-5`; ftlc: cc=1 `invalid operands '__enumerate_it<__ftl_common_it<NCR::It, NCR::Se, true>, false>' ... to binary 'operator-'`
- 判定：**known #1367 family**（ftlc 对非 common 基先 `__ftl_cmn`，ranges.hpp:1152；end() 返回 iterator 无 operator-），不重开
- 查重：`dedup-search.txt`；`issue-draft.md` 为 known 记录
