# 02-join-with-view-sentinel-sentinel - std::ranges::join_with_view<V,Pattern>::sentinel<Const>::sentinel

**判定：DIFF**

- **feature**：std::ranges::join_with_view<V,Pattern>::sentinel<Const>::sentinel（P2441R2）
- **page**：cppreference `en/cpp/ranges/join_with_view/sentinel/sentinel.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_with_view/sentinel/sentinel.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 89874946dc3d | `S_dflt=1 CS_dflt=1 same_type=1\nbegin_eq_constsent=0\nscan=5 at_end=0\nconst_scan=5\ncs2_eq=0\n` |
| clang | 0 | 0 | 89874946dc3d | `S_dflt=1 CS_dflt=1 same_type=1\nbegin_eq_constsent=0\nscan=5 at_end=0\nconst_scan=5\ncs2_eq=0\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6952-7905-9679-b552ac8a1b9c/findings/2026-12-30/ftlc-campaign/tasks/lib-018/02-join-with-view-sentinel-sentinel/case.cpp:33:47: error: cannot convert '__join_with_it<std::string*, __ranges_single_view<char>>' t`
- **三方同输出**：false
- **备注**：ftlc cc=1: join_with_view::sentinel has no converting ctor sentinel<!Const> -> sentinel<Const> (ranges::const_sentinel_t<join_with_view> = end() fails); gcc=clang cc=0; same root cause as 01 (issue-draft in 01)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

## DIFF 材料
- 最小复现：`min/repro_join_with_const_sentinel.cpp`，`probe_join_with_const_sentinel.cpp`
  - gcc/clang: cc=0 out `begin_eq=0`; ftlc: cc=1 `cannot convert '__join_with_it<...>' to '__join_with_it<..., const __ranges_single_view<char>>'`
- 根因：同 01 —— `__join_with_it` 无 `Iterator<!Const> -> Iterator<Const>` 的转换构造（`sentinel` 在 ftlc 里复用 iterator 类型）
- 查重：`dedup-search.txt`；`issue-draft.md` 为摘要，主体在 01 目录
