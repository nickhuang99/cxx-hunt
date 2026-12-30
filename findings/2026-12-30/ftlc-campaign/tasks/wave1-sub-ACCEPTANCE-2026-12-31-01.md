# wave-1 sub-batch acceptance (2026-12-30 20:02) — lib-025 + lib-064..067 re-verify

| task | batches | rows | 支持 | DIFF | HP spot-check (0.5.5 + 0.5.6 + gcc16.2 + clang23.1.7) |
|---|---|---|---|---|---|
| 01a2c6a1-6a50 [12/12] | lib-025 (C++20) | 20 | 20 | 0 | 4 cases (01-named-req, 06-span-size, 07-subrange-get, 20-set): all 4 compilers identical md5 |
| 01a2c6a0-e92d [1/3] | lib-064..067 (C++11 re-verify) | 80 | 80 | 0 | 3 cases (lib-064 vec rend, lib-065 list emplace, lib-067 deque rbegin): all 4 compilers identical md5 |

- No new issue (0 DIFF). Both batch-result.tsv have 20 rows each with 9 columns (lib-025 headerless, lib-064..067 same format).
- Commits by workers: 4184408b (lib-025), d91785f0 (lib-064..067 re-verification receipt).
- Remaining wave-1 in_progress: 16 sub-tasks (lib-014..024, 026..038, 068..075).

## Update 20:08 — lib-015 (01a2c6a1-68f2 [2/12])
- 20 rows: 19 支持 / 1 拒绝 (<debugging> header C++26 P2546R5 under -std=c++23, three-way agree) / 0 DIFF → no new issue.
- HP spot-check 4 cases (04-header-source-location, 12-allocator-traits-allocate-at-least, 15-out-ptr-t, 20-allocator-allocate-at-least) on 0.5.5/0.5.6/gcc16.2/clang23.1.7: all identical md5.
- worker commit 7d1e7b0d.
