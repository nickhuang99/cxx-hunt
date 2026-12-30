# 17-slide-sentinel-operator-cmp — 判定: DIFF

**特性**：operator== (slide_view::sentinel)（C++23）。**paper**：P2442R1。**page**：`ranges/slide view/sentinel/operator cmp`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：compares the underlying iterator of x with the underlying sentinel of y (last_ele_ == end_)
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 79b0863bbb8bc354aec7d45842151026 | `it_sent_eq=0~n=5 nonempty=1~last_eq=1~` |
| clang 23.1.7 | 0 | 0 | 79b0863bbb8bc354aec7d45842151026 | `it_sent_eq=0~n=5 nonempty=1~last_eq=1~` |
| ftlc 0.5.5 | 0 | 0 | 79b0863bbb8bc354aec7d45842151026 | `it_sent_eq=0~n=5 nonempty=1~last_eq=1~` |

**判定依据**：case 本身三方一致（cc=0/run=0，md5 相同，sentinel 比较 4 个检查点全同 gcc/clang）；但**模型特性分叉**：slide_view 在非 common forward base（FwdRange，sentinel≠iterator）上 ftlc `common_range=1` 且 `sentinel_t==iterator_t`（`end()` 永远返回 `__slide_it`，ranges.hpp:1591-1620 没有 sentinel 类型），而 gcc/clang `common_range=0`、`end()` 返回 `slide_view::sentinel`。即本页的 `slide_view::sentinel::operator==` 在 ftlc 上根本不存在，被同化到 iterator 比较。**known open #1522**（slide_view/adjacent_view/adjacent_transform_view falsely model common_range for a non-common forward base）→ no new issue；min/probe_common_range.cpp 复现（ftlc common=1 vs gcc/clang common=0）。

**DIFF 材料**：最小复现 `min/probe_common_range.cpp`（模型特性）、GitHub 查重 `dedup-search.txt`、`issue-draft.md`（指向 known #1522，no new issue）。

**判定：DIFF**
