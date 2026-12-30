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

## Update 20:21 — lib-021 (01a2c6a1-69b1 [8/12]), lib-068..071 (01a2c6a0-e95b [2/3]), lib-024 (01a2c6a1-6a1e [11/12])
- lib-021: 20 rows 20 支持 0 DIFF → 0 issue. HP 6-case spot-check incl. 20-utility-format: DIFF was HP's own harness (ran clang binary without LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 → GLIBCXX_3.4.35 missing, rc=1); with lib path gcc/clang/ftlc 0.5.5/0.5.6 all `bd14dc4381b3`. worker commit e88cffde.
- lib-068: 18 支持 + 2 DIFF (tuple get<T> / pair get<T> C++14 overload accepted under -std=c++11) → NEW issue **#1626** (godbolt 3vrePGYM1; ftlc 0.5.5/0.5.6 rc=0 `2.5`, gcc/clang rc=1).
- lib-069: 20 支持 0 DIFF.
- lib-070: 18 支持 + 2 DIFF (basic_istream::operator= protected member access via base glvalue) — worker filed #1616; HP re-verified 0.5.5/0.5.6 rc=0 ok=1, gcc/clang rc=1.
- lib-071: 19 支持 + 1 DIFF (basic_iostream::operator= same family) — added to #1516 as comment 8220522057 with both godbolt links (c4h4hdeca, GE9rdxjYT).
- lib-024: 19 支持 + 1 DIFF (common_reference_t<A,B> unrelated classes → placeholder type, same root as closed #731) → NEW issue **#1627** (godbolt YjasrWxr8; 0.5.5/0.5.6 rc=0 sizeof=1, gcc/clang rc=1). worker commit bd3451c1.

## Update 20:31 — lib-019 (01a2c6a1-696f [6/12]) + maintainer notice
- lib-019: 20 rows 18 支持 + 2 DIFF → 16-feature-test is KNOWN #701; 19-ranges-swap → NEW issue **#1628** (std::ranges::swap rejects heterogeneous arrays [range.swap]/4; godbolt bW9nsYKnc; HP re-ran 0.5.5/0.5.6 rc=1, gcc/clang rc=0 `4 6 1`, also at -std=c++20; dedup: #1613 is version-gate only, #1389 unrelated). worker commits 2b1ae352, 36d84dc7.
- Maintainer auto-notice 4 threads (third-party, no jrysana reply): 28496274859 zaydiscold C/C++ redefinition (0.5.6 a64-macos), 28500240054 zaydiscold a[--i]=a[i] wrong copy (0.5.6), 28516789218 blagodus export_name crash on system thread, 28439607672 sdcb native object/SQLite packaging — noted only, not answering on behalf.

## Update 20:50 — lib-016, lib-017, lib-020, lib-022, lib-023, lib-026..lib-029
- lib-016 (01a2c6a1-6914 [3/12], commit 544b2ab9): 20 rows 15 支持 + 5 DIFF → → **#1633** (set/multiset/map/multimap 4-arg from_range ctor P1206R7 missing) and **#1634** (generator promise_type::operator new missing for Allocator=void P2502R2). HP 4-compiler re-run: ftlc 0.5.5/0.5.6 rc=1, gcc/clang rc=0 (set 3, map 2, generator 1). 
- lib-017 (01a2c6a1-6933 [4/12]): 19 支持 + 1 DIFF (07-stack unconstrained C2 ctor) → NEW **#1632** (godbolt 9TaTPdTW5; ftlc rc=0 `2 2`, gcc/clang rc=1).
- lib-020 (01a2c6a1-698e [7/12]): 19 支持 + 1 DIFF (16-ranges-viewable-range) → known #1421 (same root at -std=c++20), no new issue.
- lib-022 (01a2c6a1-69d6 [9/12]): 19 支持 + 1 DIFF (01-cpo iter_move/iter_swap ADL const overload) → known #1056, no new issue.
- lib-023 (01a2c6a1-69f9 [10/12]): 19 支持 + 1 DIFF (15-feature-test __cplusplus=202302L under -std=c++20) → known #1619 (documented C++23 alias), no new issue.
- lib-026..lib-029 (01a2c6a1-6469 [1/3], commit 06aca425): lib-026 20 支持, lib-028 20 支持, lib-029 20 支持, lib-027 19 支持 + 1 DIFF (11 counted_iterator operator- default_sentinel not constexpr) → NEW **#1635** (godbolt PnddP9s56; ftlc 0.5.5/0.5.6 rc=1, gcc/clang rc=0 `d1=-4 d2=4`).

## Update 20:58 — lib-014 (01a2c6a1-68cf [1/12])
- lib-014: 20 rows 15 支持 + 5 DIFF (commit 8ca339ee). known: 2 basic_spanbuf::seekoff, 3 seekpos → #826; 9 basic_ospanstream::rdbuf → #825; 19 operator new → #1057. NEW: 15-thread-id-formatter → **#1636** (std::formatter<std::thread::id> accepts ill-formed specs {:d}/{:s}/{:x}, P2693R1; HP 4-compiler: ftlc 0.5.5/0.5.6 rc=0 `eq_lt=1 w20=36 d=36`, gcc/clang rc=1 consteval __throw_format_error, same at -std=c++26; godbolt ohMeebs9G; dedup: only #1251 stacktrace, different).
- inbox: PM heartbeat said 5 pending, actual pending=0 (all events already taken); queue 14 completed / 4 in_progress / 0 pending.

## Update 21:06 — lib-030..lib-033 (01a2c6a1-6489 [2/3], commit ff2a8413) + maintainer notice
- lib-030 20 支持, lib-031 20 支持.
- lib-032: 17 支持 + 2 DIFF + 1 ftlc-unsupported (tzdb) → NEW **#1637** (chrono local_info/sys_info operator<< missing [chrono.sysinfo.observers]; godbolt sGYddGn69) and **#1638** (formatter<local_info>/<sys_info> missing, `incomplete type std::tuple_size<sys_info>`; godbolt o7ss9nxvh). HP 4-compiler: ftlc 0.5.5/0.5.6 rc=1, gcc/clang rc=0.
- lib-033: 17 支持 + 2 DIFF + 1 unsupported → same two issues (#1637 sys_info operator<<, #1638 sys_info formatter); leap_second no tzdb documented.
- Maintainer notice (4 threads, blagodus a64-macos 0.5.6, no jrysana reply): 28517030458 lambda non-constexpr local const without capture accepted; 28492651478 dlsym fn ptr float arg; 28517029846 data member vs static member fn same name; 28517029724 enum name shadowing outer struct — noted only.

## Update 21:16 — lib-034..lib-038 (01a2c6a1-64a8 [3/3], commit 62aad1b2)
- lib-034 20 支持, lib-035 20 支持, lib-036 20 支持 (HP spot-check 01 time_point/error_code/tuple: md5 match).
- lib-037: 18 支持 + 1 DIFF + 1 拒绝 → 01-header-generator (C++23 <generator> accepted at -std=c++20) = known family #1391 (newer-standard leak); 13 <hazard_pointer> three-way 拒绝; no new issue. HP re-ran 0.5.5/0.5.6 rc=0 `3`, gcc rc=1.
- lib-038: 16 支持 + 1 DIFF + 1 unsupported + 2 拒绝 → 10-header-expected = known #1383 (C++23 <expected> accepted at -std=c++20); 06 <strstream> documented unsupported; <rcu>/<linalg> three-way 拒绝; no new issue. HP re-ran 0.5.5/0.5.6 rc=0 `5 1`, gcc rc=1.

## Update 21:30 — lib-018 (01a2c6a1-6952 [5/12], commit 431c011f)
- lib-018: 20 rows 15 支持 + 5 DIFF. known: 06 sentinel operator== and 07 operator- → #1367 common_range family. NEW: 01/02 join_with_view iterator/sentinel converting ctor from !Const missing → **#1639** (godbolt 8jcYMd9sd; ftlc 0.5.5/0.5.6 rc=1, gcc/clang rc=0 `deref=a eq=0`); 03 enumerate_view::iterator lacks iterator_concept/iterator_category → **#1640** (godbolt xca45nYjv; ftlc `concept=0 category=0`, gcc/clang `1 1`).
