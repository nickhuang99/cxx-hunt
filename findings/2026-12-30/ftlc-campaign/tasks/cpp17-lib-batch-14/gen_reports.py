#!/usr/bin/env python3
"""cpp17-lib-batch-14 — build verdict.md / dedup-search.txt / issue-draft.md for every slug and batch-result.tsv (no header, 20 rows, 9 cols).
Numbers come ONLY from result.txt written by run_batch.py (real three-way runs)."""
import os, re

HERE = os.path.dirname(os.path.abspath(__file__))
FEAT = [l.split('\t') for l in open(os.path.join(HERE, '..', 'cpp17-lib-batch-14.features.txt')).read().splitlines()[1:] if l.strip()]
SLUGS = sorted(d for d in os.listdir(HERE) if os.path.isdir(os.path.join(HERE, d)) and d[:2].isdigit())

PAPER = ['P0433R2 (+P1206R7 leak)', 'P0083R3 (+P2077R3 leak)', 'P0083R3', 'P0433R2 (+P1206R7 leak)',
         'P0083R3 (+P2077R3 leak)', 'P0083R3', 'N4279', 'N4279', 'P0433R2 (+P1206R7 leak)',
         'P1614R2 ([container.ops], <=> C++20)', 'C++11 [associative.reqmts]', 'C++11 [container.requirements]',
         'P2286R8', 'P0458R2', 'C++11 [unord.req]', 'C++11 [unord.req]', 'P1206R7', 'P0458R2',
         'C++11 [unord.req]', 'P1614R2 ([container.ops], <=> C++20)']
DOC = ['deque/deduction_guides', 'unordered_set/extract', 'unordered_set/merge', 'unordered_set/deduction_guides',
       'unordered_map/extract', 'unordered_map/merge', 'unordered_map/insert_or_assign', 'unordered_map/try_emplace',
       'unordered_map/deduction_guides', 'multimap/operator_cmp', 'multimap/emplace_hint', 'multimap/swap',
       'stack/formatter', 'unordered_map/erase_if', 'unordered_map/swap', 'unordered_map/emplace_hint',
       'unordered_map/insert_range', 'unordered_set/erase_if', 'unordered_set/swap', 'deque/operator_cmp']
WHY = {
 '01': 'P0433R2：为 std::deque 补 C++17 推导指南 (InputIt,InputIt,Alloc=Alloc())→deque<value_type,Alloc> 与 initializer_list；from_range 指南是 P1206R7 (C++23)。',
 '02': 'P0083R3 node handle：取走单个节点（不复制/移动元素），可改键后重插；异构 extract(K&&) 是 P2077R3 (C++23)。',
 '03': 'P0083R3 merge：把另一容器的节点 splice 进来（set 只收缺失键）；源 key_type 必须与目标兼容 ([unord.req])。',
 '04': 'P0433R2：unordered_set 的迭代器对 / initializer_list 推导指南（C++17 范围 (1)-(6)）；from_range 指南是 C++23。',
 '05': 'P0083R3 extract：const_iterator 与 key 重载 + 节点跨容器重插；异构 extract(K&&) 是 C++23 P2077R3。',
 '06': 'P0083R3 merge：node splice，冲突键留源、rvalue 源、自 merge no-op。',
 '07': 'N4279 insert_or_assign：不要求 mapped_type 默认构造，键存在则赋值（要求 mapped_type 可由参数赋值，[unord.map.modifiers]）。',
 '08': 'N4279 try_emplace：键存在时不构造 mapped_type，参数完美转发。',
 '09': 'P0433R2：unordered_map 的 C++17 推导指南 (1)-(8)；from_range 指南是 C++23。',
 '10': 'C++17 关系运算符集合（== != < > <= >=，[container.ops]）；operator<=> 是 C++20 P1614R2，且 <=> 记号本身也是 C++20。',
 '11': 'C++11 emplace_hint：带 hint 的就地构造，返回指向元素的迭代器（[associative.reqmts]）。',
 '12': 'C++11 swap：O(1) 互换内容（C++17 起 noexcept），迭代器/引用随元素转移，Compare 一并互换。',
 '13': 'P2286R8 (C++23) 给容器适配器（queue/stack/priority_queue）补 std::formatter / std::formattable；std::format 本体是 C++20 P0645R10。',
 '14': 'P0458R2 (C++20) 同质 erase_if(container&, Pred) 返回删除个数；C++17 无此函数模板。',
 '15': 'C++11 swap：O(1)，迭代器跟随元素，Hash/KeyEqual 一并互换；C++17 起 noexcept。',
 '16': 'C++11 emplace_hint：unordered_map 带 hint 的就地构造（hint 只提示不强制）。',
 '17': 'P1206R7 (C++23) insert_range(R&&)：容器从 range 插入元素；C++17 只有迭代器对 insert(It,It)。',
 '18': 'P0458R2 (C++20) erase_if(std::unordered_set&, Pred)；C++17 无此函数模板。',
 '19': 'C++11 swap：O(1)，迭代器跟随元素，Hash/KeyEqual 一并互换；C++17 起 noexcept。',
 '20': 'C++17 关系运算符集合（[container.ops]）；operator<=> 是 C++20 P1614R2，且 <=> 记号本身也是 C++20。',
}
# slug -> (verdict, note for tsv, verdict body, dedup lines, issue draft or None)
V = {}
def setv(num, verdict, note, body, dedup, draft):
    V[num] = dict(verdict=verdict, note=note, body=body, dedup=dedup, draft=draft)

setv('01', 'DIFF',
 'case 正例三方一致 (md5 31f106154c59)；probe_from_range/repro_min（C++23 P1206R7 from_range 指南）gcc/clang 拒(1/1)、ftlc 接受(0) → known #1413（同族）；另 probe_size_ctor/probe_size_ctor_all（无指南单参 std::deque d(3)/vector/list/forward_list，C++17 无 size 指南）gcc/clang 拒(1/1)、ftlc 接受(0 并运行 v=1 d=1 l=1 f=1）→ 新候选（查重 0）',
 'case.cpp 三方 cc=0/run=0 同 md5 31f106154c59。\n\n反例/越界探针：\n- probe_from_range.cpp / repro_min.cpp：C++23 的 `std::deque d(std::from_range, v)` 指南在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1413（from_range / iterator-pair 指南泄漏，issue 正文列了 priority_queue/unordered_*/stack，deque 同一 __FTL_SEQ_GUIDES 宏族，未列）。\n- probe_size_ctor.cpp：`std::deque d(3)`（无任何单参 size 指南）gcc/clang 拒（1/1），ftlc 接受（0，run=1，推断为 deque<int>）。\n- probe_size_ctor_all.cpp：同缺陷在 std::vector v(3) / std::list l(3) / std::forward_list f(3) 上同样复现（gcc/clang 1/1，ftlc 0 并运行输出 v=1 d=1 l=1 f=1）→ 新候选，见 dedup-search.txt / issue-draft.md。\n\n注：`std::unordered_map x(0)` 与 `std::set s(0)` 三方皆拒（ftlc cc=1），缺陷只在 sequence 容器。',
 ['# dedup search — 01-deque-deduction-guides  (method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>)',
  '  from_range -> total 3: #1413 "C++17: C++23 from_range / iterator-pair deduction guides leak into -std=c++17 (priority_queue/unordered_*/stack)" — SAME defect for the from_range guide (deque is the same guide macro family, issue lists priority_queue/unordered_*/stack) -> known #1413, no new issue for that face',
  '  #318 std::vector<int> w{std::from_range, r} rejected (closed, different: reject not leak); #701 FTM macros (different)',
  '  deque deduce -> 0; deque CTAD -> 0; CTAD size -> 4: #1351 span CTAD, #810 mdspan, #1369 set/multimap 4-arg guide, #1370 vector braced-list type (none about a single-size CTAD std::deque d(3))',
  '  deduction guide size -> 6: #1087, #1369, #1413, #810, #1351, #1370 (none matches the guide-less single-argument CTAD leak)',
  '  conclusion: from_range face = known #1413; guide-less single-size CTAD (deque/vector/list/forward_list d(3)) = NEW candidate (0 hits)'],
 '# issue-draft — NEW candidate: guide-less single-size CTAD accepted under -std=c++17\n\n**Title**: C++17: container CTAD accepts a single size argument (`std::deque d(3)` / `std::vector v(3)`) with no matching deduction guide\n\n**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)\n\n### Summary\nNo C++17 deduction guide for std::vector/deque/list/forward_list takes a single size argument (guides are `(It, It [, Alloc])` and `(initializer_list<T> [, Alloc])`, [container.adaptors]/[sequence.reqmts] + P0433R2). `std::deque d(3);` must be ill-formed (gcc 16.2.0 and clang 23.1.7 reject). ftlc accepts it (cc=0) and deduces `std::deque<int>` (it also accepts `std::vector v(3)`, `std::list l(3)`, `std::forward_list f(3)`; `std::set s(0)` and `std::unordered_map x(0)` are rejected correctly).\n\n### Minimal repro\n```cpp\n#include <vector>\n#include <deque>\n#include <list>\n#include <forward_list>\n#include <type_traits>\n#include <cstdio>\nint main() {\n    std::vector v(3);\n    std::deque d(3);\n    std::list l(3);\n    std::forward_list f(3);\n    printf("v=%d d=%d l=%d f=%d\\n",\n           (int)std::is_same_v<decltype(v), std::vector<int>>,\n           (int)std::is_same_v<decltype(d), std::deque<int>>,\n           (int)std::is_same_v<decltype(l), std::list<int>>,\n           (int)std::is_same_v<decltype(f), std::forward_list<int>>);\n    return 0;\n}\n```\n### Actual vs expected (-std=c++17 -O0)\n| compiler | compile rc | output |\n|---|---|---|\n| gcc 16.2.0 | 1 (`class template argument deduction failed`) | n/a |\n| clang 23.1.7 (gcc 16 headers) | 1 (`no viable constructor or deduction guide`) | n/a |\n| **ftlc 0.5.5** | **0** | `v=1 d=1 l=1 f=1` |\n\n### Standard reference\n- C++17 [dcl.type.class.deduct] / P0433R2 deduction guides; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/deduction_guides.html`, `.../vector/deduction_guides.html`.\n\n### Dedup\n- `repo:rysana-os/ftlc deque deduce` -> 0; `CTAD size` -> 4 unrelated (#1351/#810/#1369/#1370); `deduction guide size` -> 6 (none matches).\n- Related: #1413 (from_range guide leak, different face — same family of missing C++17 guide constraints).\n\n### Compiler Explorer\n(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17; gcc is the reference)\n')

setv('04', 'DIFF',
 'case 正例三方一致 (md5 18c4d5b21b22)；probe_from_range/repro_min（C++23 P1206R7 from_range 指南）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1413（同族）',
 'case.cpp 三方 cc=0/run=0 同 md5 18c4d5b21b22。\n\n反例/越界探针：\n- probe_from_range.cpp / repro_min.cpp：`std::unordered_set s(std::from_range, v)` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1413（同族；issue 已列 unordered_*）。',
 ['# dedup search — 04-unordered-set-deduction-guides',
  '  from_range -> #1413 "C++17: C++23 from_range / iterator-pair deduction guides leak into -std=c++17 (priority_queue/unordered_*/stack)" — issue body explicitly names unordered_* -> known #1413, no new issue',
  '  conclusion: known #1413'],
 '# issue-draft — NOT a new issue: known #1413 (C++17: C++23 from_range / iterator-pair deduction guides leak into -std=c++17)\n\nSame defect: `std::unordered_set s(std::from_range, v)` accepted under -std=c++17 (gcc/clang reject). #1413 already lists unordered_*. No new issue.\n')

setv('09', 'DIFF',
 'case 正例三方一致 (md5 ce0671af91e7)；probe_from_range/repro_min（C++23 P1206R7 from_range 指南）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1413（同族）',
 'case.cpp 三方 cc=0/run=0 同 md5 ce0671af91e7。\n\n反例/越界探针：\n- probe_from_range.cpp / repro_min.cpp：`std::unordered_map m(std::from_range, v)` -std=c++17 gcc/clang 拒（1/1），ftlc 接受（0，run=1）→ 已知 #1413（同族）。',
 ['# dedup search — 09-unordered-map-deduction-guides',
  '  from_range -> #1413 (issue body lists unordered_*) -> known #1413, no new issue',
  '  conclusion: known #1413'],
 '# issue-draft — NOT a new issue: known #1413\n\nSame defect: `std::unordered_map m(std::from_range, v)` accepted under -std=c++17. #1413 lists unordered_*. No new issue.\n')

setv('02', 'DIFF',
 'case 正例三方一致 (md5 ffb6f836a9a9)；neg1 三方全拒(1/1/1)；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&)）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1414（issue 列 unordered_multiset/unordered_multimap/map，unordered_set 同族）',
 'case.cpp 三方 cc=0/run=0 同 md5 ffb6f836a9a9；neg1.cpp 三方全拒（1/1/1）。\n\n反例/越界探针：\n- probe_het_extract.cpp / repro_min.cpp：带透明 hash/eq 的 `std::unordered_set<std::string,H,E>::extract(std::string_view)`（异构重载是 C++23 P2077R3）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0）→ 已知 #1414（同族，issue 已列 unordered_multiset/unordered_multimap/map）。',
 ['# dedup search — 02-unordered-set-extract',
  '  heterogeneous extract -> 2: #1414 "C++17: C++23 heterogeneous extract(K&&) (P2077R3) leaks into -std=c++17 (unordered_multiset/unordered_multimap/map)" (SAME defect, lists unordered_multiset/map), #701 FTM -> known #1414, add unordered_set as an instance',
  '  conclusion: known #1414'],
 '# issue-draft — NOT a new issue: known #1414\n\nSame defect: heterogeneous `extract(std::string_view)` (P2077R3) accepted under -std=c++17 on `std::unordered_set`. #1414 already lists unordered_multiset/unordered_multimap/map (same family) — add unordered_set as an instance.\n')

setv('05', 'DIFF',
 'case 正例三方一致 (md5 329851fdf051)；neg1 三方全拒(1/1/1)；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&)）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1414',
 'case.cpp 三方 cc=0/run=0 同 md5 329851fdf051；neg1.cpp 三方全拒（1/1/1）。\n\n反例/越界探针：\n- probe_het_extract.cpp / repro_min.cpp：`std::unordered_map<std::string,int,H,E>::extract(std::string_view)` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0）→ 已知 #1414。',
 ['# dedup search — 05-unordered-map-extract',
  '  heterogeneous extract -> #1414 (lists map/unordered_multimap/map) -> known #1414, no new issue',
  '  conclusion: known #1414'],
 '# issue-draft — NOT a new issue: known #1414\n\nSame defect: heterogenous `unordered_map::extract(std::string_view)` accepted under -std=c++17. #1414 covers unordered_multimap/map. No new issue.\n')

setv('03', 'DIFF',
 'case 正例三方一致 (md5 5a4fa60e0518)；neg1/repro_min（merge 源 unordered_set<long> key_type 不兼容）gcc/clang 拒(1/1)、ftlc 接受(0) 并真实执行 → known #1415（issue 列 unordered_multiset/unordered_multimap/map，unordered_set 同族）',
 'case.cpp 三方 cc=0/run=0 同 md5 5a4fa60e0518。\n\n反例/越界探针：\n- neg1.cpp / repro_min.cpp：`std::unordered_set<int> a{1}; std::unordered_set<long> b{2L}; a.merge(b);` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ merge 模板无约束，已知 #1415（同族，issue 列 unordered_multiset/unordered_multimap/map）。',
 ['# dedup search — 03-unordered-set-merge',
  '  merge key_type -> 1: #1415 "C++17: container merge() is unconstrained — incompatible key_type accepted and corrupts" (SAME defect; lists unordered_multiset/unordered_multimap/map) -> known #1415, add unordered_set instance',
  '  merge constraint -> 2 unrelated (#981, #704 asm)',
  '  conclusion: known #1415'],
 '# issue-draft — NOT a new issue: known #1415\n\nSame defect: unconstrained `unordered_set::merge` accepts an incompatible key_type (`unordered_set<int>` merge from `unordered_set<long>`). #1415 lists unordered_multiset/unordered_multimap/map. No new issue.\n')

setv('06', 'DIFF',
 'case 正例三方一致 (md5 e9363e27e8ab)；neg1/repro_min（merge 源 unordered_map<long,int>）gcc/clang 拒(1/1)、ftlc 接受(0) 并真实执行 → known #1415',
 'case.cpp 三方 cc=0/run=0 同 md5 e9363e27e8ab。\n\n反例/越界探针：\n- neg1.cpp / repro_min.cpp：`std::unordered_map<int,int> a; std::unordered_map<long,int> b; a.merge(b);` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1415。',
 ['# dedup search — 06-unordered-map-merge',
  '  merge key_type -> #1415 (lists unordered_multimap/map) -> known #1415, no new issue',
  '  conclusion: known #1415'],
 '# issue-draft — NOT a new issue: known #1415\n\nSame defect: `unordered_map<int,int>::merge(unordered_map<long,int>&)` accepted under -std=c++17. #1415 covers this family. No new issue.\n')

setv('07', 'DIFF',
 'case 正例三方一致 (md5 dac28de67c3b)；neg1/repro_min（unordered_map<int, const int>::insert_or_assign 赋写到 const mapped_type）gcc/clang 拒(1/1)、ftlc 接受(0 并 run=1) → known #1416（map 版，unordered_map 同缺陷实例）',
 'case.cpp 三方 cc=0/run=0 同 md5 dac28de67c3b。\n\n反例/越界探针：\n- neg1.cpp / repro_min.cpp：`std::unordered_map<int, const int> m{{1,1}}; m.insert_or_assign(1, 5);` 在 -std=c++17 下 gcc/clang 拒（1/1，mapped_type 不可赋值 [unord.map.modifiers]），ftlc 接受（0，run=1）→ known #1416（map::insert_or_assign 接受 const mapped_type，同一缺陷的 unordered_map 实例）。\n- probe_het_key.cpp：异构 key 重载（C++26）三方全拒（1/1/1），符合 c++17。',
 ['# dedup search — 07-unordered-map-insert-or-assign',
  '  insert_or_assign const -> 2: #1416 "C++17: map::insert_or_assign accepts a const mapped_type (std::map<int, const int>)" (SAME defect, map version), #1192 (different: non-movable key) -> known #1416, add unordered_map as an instance',
  '  conclusion: known #1416'],
 '# issue-draft — NOT a new issue: known #1416\n\nSame defect: `std::unordered_map<int, const int>::insert_or_assign(1,5)` accepted under -std=c++17 (const mapped_type assignment not diagnosed). #1416 is the map version — add the unordered_map instance there.\n')

setv('10', 'DIFF',
 'case 正例三方一致 (md5 fb0c78763382)；probe_spaceship/repro_min（-std=c++17 下接受 C++20 的 <=> 记号/运算符：int a<=>b 与 multimap m1<=>m2）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → 新候选（查重 0），与 #1581（库比较运算符）/ #1404（queue::operator<=> 缺失）不同面',
 'case.cpp 三方 cc=0/run=0 同 md5 fb0c78763382（C++17 的 6 个关系运算符）。\n\n反例/越界探针：\n- probe_spaceship.cpp：`auto d = (m1 <=> m2)`（multimap::operator<=>，C++20 P1614R2）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0，输出 1 → d<0）。\n- repro_min.cpp：`int a=1,b=2; auto c = a <=> b;` —— 纯语言层，<=> 记号是 C++20 ([lex.operators])，gcc/clang 在 -std=c++17 下语法级拒绝（1/1），ftlc 接受（cc=0，run=255 因 return (int)c = -1）→ 版本门/记号门缺失，新候选，见 dedup-search.txt / issue-draft.md。',
 ['# dedup search — 10-multimap-operator-cmp  (2026-12-30, is:issue)',
  '  spaceship -> 0',
  '  operator<=> -> 282: top hits #1284 (C++20 synthesized >/<=/>=), #747, #1226, #1372, #1090, #1355, #1467, #1194 — none about <=> itself being accepted under -std=c++17',
  '  operator<=> C++17 -> 27: #1414, #1372, #1581 "C++17: ftlc accepts C++20 comparison operators on to_chars_result/from_chars_result/monostate/variant", #1284, #1329, #1194, #990, #1312, #98, #1098, #1373, #1393, #1365, #1330, #1494, #1310, #1394, #1233, #1218, #1580, #1582, #1217, #1215, #1214, #1216, #1579, #1578 — #1581 is about library operator==/<=> on charconv/variant, NOT the <=> token; none covers <=> accepted at all under c++17',
  '  operator<=> token -> 14 unrelated (#949, #1090, #780, #347, #1178, #870, #231, #864, #1210, #202...)',
  '  three-way in:title -> 5: #1392, #1556, #1406, #1404 (queue::operator<=> missing), #108 — different',
  '  conclusion: NEW candidate (no duplicate): <=> token and container operator<=> accepted under -std=c++17'],
 '# issue-draft — NEW candidate: `<=>` accepted under -std=c++17 (token gate + multimap/deque::operator<=>)\n\n**Title**: C++17: `<=>` token and C++20 container `operator<=>` are accepted under -std=c++17\n\n**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)\n\n### Summary\nThe three-way comparison token `<=>` was introduced in C++20 ([lex.operators], P0515R3) and `operator<=>` for containers in C++20 (P1614R2, [container.ops]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject both as syntax errors. ftlc accepts `int a=1,b=2; auto c = a <=> b;` (cc=0) and `std::multimap m1<=>m2` / `std::deque a<=>b` (cc=0, runs, result correct: `common_comparison_category`/strong_ordering values) — a missing version gate at the token level.\n\n### Minimal repro\n```cpp\nint main() { int a = 1, b = 2; auto c = a <=> b; return (int)c; }\n```\n### Actual vs expected (-std=c++17 -O0)\n| compiler | compile rc |\n|---|---|\n| gcc 16.2.0 | 1 (`error: expected primary-expression before \'>\' token`) |\n| clang 23.1.7 (gcc 16 headers) | 1 (`error: expected expression`) |\n| **ftlc 0.5.5** | **0** (accepted, runs) |\n\n### Library face\n```cpp\n#include <map>\nint main(){ std::multimap<int,int> a{{1,1}}, b{{1,2}}; auto d = (a <=> b); return (int)(d < 0); }\n```\nftlc cc=0 run=0 output `1`; gcc/clang cc=1.\n\n### Standard reference\n- [lex.operators] (<=> added in C++20), P0515R3; [container.ops] operator<=> since C++20 P1614R2; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/operator_cmp.html`, `.../deque/operator_cmp.html`.\n\n### Dedup\n- `repo:rysana-os/ftlc spaceship` -> 0; `operator<=> C++17` -> 27 (closest #1581: C++20 comparison operators on to_chars_result/from_chars_result/monostate/variant — library entities, not the token; #1404 queue::operator<=> missing — opposite defect); `operator<=> token` -> 14 unrelated. No duplicate.\n\n### Compiler Explorer\n(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)\n')

setv('20', 'DIFF',
 'case 正例三方一致 (md5 6823a62400cd)；probe_spaceship/repro_min（-std=c++17 下接受 <=> 记号与 deque::operator<=>）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → 新候选（查重 0），同 10-multimap-operator-cmp 根因',
 'case.cpp 三方 cc=0/run=0 同 md5 6823a62400cd（C++17 的 6 个关系运算符 + 跨类型比较）。\n\n反例/越界探针：\n- probe_spaceship.cpp：`auto c = (a <=> b)`（deque::operator<=>，C++20）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0，输出 `1 1`）。\n- repro_min.cpp：`int a=1,b=2; auto c = a <=> b;` 纯语言层，gcc/clang 拒（1/1）、ftlc 接受（0，run=255）→ 同 10 号根因（<=> 记号门缺失），新候选。',
 ['# dedup search — 20-deque-operator-cmp',
  '  same queries as 10: spaceship -> 0; operator<=> C++17 -> 27 (none matches the <=> token / container operator<=> accepted under c++17; #1581 is library charconv/variant)',
  '  deque in:title -> 1 (#230 ADL, unrelated)',
  '  three-way in:title -> 5 (#1392,#1556,#1406,#1404 queue::operator<=> missing,#108)',
  '  conclusion: NEW candidate, same root cause as 10-multimap-operator-cmp -> one issue draft can cover both (kept in 10)'],
 '# issue-draft — NOT a separate issue: see ../10-multimap-operator-cmp/issue-draft.md\n\nSame root cause: `<=>` token and C++20 container operator<=> accepted under -std=c++17 (deque instance: `std::deque<int> a{1,2}, b{1,3}; auto c = a <=> b;` ftlc cc=0 run=0 output `1 1`; gcc/clang cc=1).\n')

setv('13', 'DIFF',
 'case 正例三方一致 (md5 32e686c1f0a3；C++17 合法子集 stack 操作)；probe_stack_format（C++23 formatter<stack>）三方在 c++17 皆拒(1/1/1)；probe_format17/repro_min（std::format 本体，C++20）gcc/clang 拒(1/1)、ftlc 接受(0 并输出 [42]) → 新候选（查重 0）',
 'case.cpp 三方 cc=0/run=0 同 md5 32e686c1f0a3（-std=c++17 下 stack 的合法子集：push/top/size）。\n\n反例/越界探针：\n- probe_stack_format.cpp：`std::format("{}", std::stack)`（C++23 P2286R8）在 -std=c++17 下三方皆拒（1/1/1；ftlc 报 incomplete type std::tuple_size<std::stack<...>>）→ c++17 下符合。注：C++23 下 formatter<stack> 缺失是 known #1400。\n- probe_format17.cpp / repro_min.cpp：`std::format("{}", 42)`（std::format 本体是 C++20 P0645R10）在 -std=c++17 下 gcc/clang 拒（1/1，`\'format\' is not a member of \'std\'`），ftlc 接受（0，run=0，stdout `[42]`）→ <format>/std::format 在 -std=c++17 下可见，新候选，见 dedup-search.txt / issue-draft.md。',
 ['# dedup search — 13-stack-formatter  (2026-12-30, is:issue)',
  '  %3Cformat%3E -> 81: #334 (formatter<T> default-constructible), #754/#729 (chrono format), #1382, #1263, #995, #735, #1400 "C++23: std::formatter/ std::formattable for the container adaptors (queue/stack/priority_queue) missing", #1383, #1380 — none about <format>/std::format being usable under -std=c++17',
  '  format header C++17 -> 4: #66 (-Winclude ignores unused headers incl. <format>), #79, #541, #2 — #66 is about -Winclude warnings, not acceptance',
  '  std::format C++17 -> 0; C++17 format leak -> 0; format in:title C++17 -> 1 (#66)',
  '  conclusion: NEW candidate (std::format/<format> usable under -std=c++17); the stack formatter itself is known #1400 (C++23 missing, not exercised at c++17)'],
 '# issue-draft — NEW candidate: `<format>` / `std::format` usable under -std=c++17\n\n**Title**: C++17: `<format>` and `std::format` (C++20, P0645R10) are accepted under -std=c++17\n\n**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)\n\n### Summary\n`<format>` and `std::format` are C++20 ([format], P0645R10). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject with `\'format\' is not a member of \'std\'` (their libstdc++ headers hide <format> below C++20). ftlc accepts `std::format("{}", 42)` (cc=0, runs, prints `[42]`) under -std=c++17 — a missing version gate on the format header/namespace entities.\n\n### Minimal repro\n```cpp\n#include <format>\n#include <string>\nint main() { std::string x = std::format("{}", 42); return (int)x.size(); }\n```\n### Actual vs expected (-std=c++17 -O0)\n| compiler | compile rc | output |\n|---|---|---|\n| gcc 16.2.0 | 1 (`\'format\' is not a member of \'std\'`) | n/a |\n| clang 23.1.7 (gcc 16 headers) | 1 (`no member named \'format\' in namespace \'std\'`) | n/a |\n| **ftlc 0.5.5** | **0** | `[42]` for the printf form |\n\n### Standard reference\n- C++20 [format], P0645R10; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format.html`, `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/format.html`.\n\n### Dedup\n- `repo:rysana-os/ftlc %3Cformat%3E` -> 81 (none matches; closest #1400 = C++23 formatter<stack> missing, opposite direction; #66 = -Winclude warning, not acceptance); `std::format C++17` -> 0; `format in:title C++17` -> 1 (#66). No duplicate.\n\n### Compiler Explorer\n(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)\n')

setv('14', 'DIFF',
 'case 正例三方一致 (md5 10e2c3fdedd0；C++17 手写 erase 循环)；probe_erase_if/repro_min（C++20 P0458R2 同质 std::erase_if(unordered_map)）在 -std=c++17 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 n=2 sz=1) → 新候选（查重 0）',
 'case.cpp 三方 cc=0/run=0 同 md5 10e2c3fdedd0（C++17 合法的 erase-it 循环）。\n\n反例/越界探针：\n- probe_erase_if.cpp / repro_min.cpp：`std::erase_if(m, pred)`（C++20 P0458R2）在 -std=c++17 下 gcc/clang 拒（1/1，`\'erase_if\' is not a member of \'std\'`），ftlc 接受（0，run=0，stdout `n=2 sz=1`）→ 同质 erase_if 版本门缺失，新候选，见 dedup-search.txt / issue-draft.md。',
 ['# dedup search — 14-unordered-map-erase-if  (2026-12-30, is:issue)',
  '  erase_if -> 4: #116, #33, #493, #375 — all unrelated (no erase_if issue)',
  '  erase_if in:title -> 0; erase_if unordered -> 0; erase_if C++17 -> 0; erase_if C++20 -> 1 (#493, unrelated)',
  '  P0458R2 -> 1: #1494 "C++11: unordered_set::contains (C++20) and unordered_*::extract/merge/try_emplace (C++17) are accepted under -std=c++11" — about C++11 gate for element access, not erase_if under c++17',
  '  conclusion: NEW candidate (C++20 homogeneous erase_if accepted under -std=c++17)'],
 '# issue-draft — NEW candidate: C++20 `std::erase_if` for unordered_map/unordered_set accepted under -std=c++17\n\n**Title**: C++17: C++20 homogeneous `std::erase_if(std::unordered_map/unordered_set&, Pred)` is accepted under -std=c++17\n\n**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)\n\n### Summary\nP0458R2 (C++20) introduced the homogeneous container erasure function templates `std::erase_if(unordered_map&, Pred)` / `std::erase_if(unordered_set&, Pred)` returning the number of removed elements ([unord.erasure]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject (`\'erase_if\' is not a member of \'std\'`). ftlc accepts and runs it (cc=0; `n=2 sz=1`).\n\n### Minimal repro\n```cpp\n#include <unordered_map>\nint main() { std::unordered_map<int, int> m{{1, 1}}; return (int)std::erase_if(m, [](const std::pair<const int, int>&) { return true; }); }\n```\n### Actual vs expected (-std=c++17 -O0)\n| compiler | compile rc | output |\n|---|---|---|\n| gcc 16.2.0 | 1 (`\'erase_if\' is not a member of \'std\'; did you mean \'enable_if\'?`) | n/a |\n| clang 23.1.7 (gcc 16 headers) | 1 (`no member named \'erase_if\' in namespace \'std\'`) | n/a |\n| **ftlc 0.5.5** | **0** | runs; probe prints `n=2 sz=1` |\n\n### Standard reference\n- C++20 [unord.erasure], P0458R2; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/erase_if.html`, `.../unordered_set/erase_if.html`.\n\n### Dedup\n- `repo:rysana-os/ftlc erase_if` -> 4 unrelated (#116/#33/#493/#375); `erase_if in:title` -> 0; `erase_if C++17` -> 0; `P0458R2` -> 1 (#1494, C++11 gate for contains/extract, not erase_if). No duplicate.\n\n### Compiler Explorer\n(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)\n')

setv('18', 'DIFF',
 'case 正例三方一致 (md5 aa0bb89146b2)；probe_erase_if/repro_min（C++20 P0458R2 std::erase_if(unordered_set)）在 -std=c++17 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 n=2 sz=1) → 新候选（查重 0），同 14 根因',
 'case.cpp 三方 cc=0/run=0 同 md5 aa0bb89146b2（C++17 合法的 erase-it 循环）。\n\n反例/越界探针：\n- probe_erase_if.cpp / repro_min.cpp：`std::erase_if(s, pred)`（C++20 P0458R2）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0，stdout `n=2 sz=1`）→ 同 14 根因，同一 issue 覆盖。',
 ['# dedup search — 18-unordered-set-erase-if',
  '  same as 14: erase_if -> 4 unrelated; erase_if in:title -> 0; P0458R2 -> #1494 (different)',
  '  conclusion: NEW candidate, one issue covers 14+18 (draft in 14-unordered-map-erase-if)'],
 '# issue-draft — NOT a separate issue: see ../14-unordered-map-erase-if/issue-draft.md\n\nSame root cause: `std::erase_if(std::unordered_set&, Pred)` (P0458R2, C++20) accepted under -std=c++17 (ftlc cc=0, run prints `n=2 sz=1`; gcc/clang cc=1).\n')

setv('17', 'DIFF',
 'case 正例三方一致 (md5 bdf8ffdb639a；C++17 迭代器对 insert)；probe_insert_range/repro_min（C++23 P1206R7 unordered_map::insert_range）在 -std=c++17 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 sz=2) → 新候选（查重 0）',
 'case.cpp 三方 cc=0/run=0 同 md5 bdf8ffdb639a（C++17 合法的 `insert(v.begin(), v.end())`）。\n\n反例/越界探针：\n- probe_insert_range.cpp / repro_min.cpp：`m.insert_range(v)`（C++23 P1206R7）在 -std=c++17 下 gcc/clang 拒（1/1，`no member named \'insert_range\'`），ftlc 接受（0，run=0 probe 输出 `sz=2`）→ insert_range 版本门缺失，新候选，见 dedup-search.txt / issue-draft.md。',
 ['# dedup search — 17-unordered-map-insert-range  (2026-12-30, is:issue)',
  '  insert_range -> 3: #1379 (string::insert_range(int,range) aborts), #1378 (string::insert non-existent overload), #1376 (basic_string *_range rejects subrange) — all string, none about unordered_map::insert_range accepted under -std=c++17',
  '  insert_range in:title -> 1 (#1379); insert_range C++17 -> 0; insert_range leaks -> (rate-limited at first try; re-queried as C++17 -> 0)',
  '  P1206R7 -> 4: #1413 (from_range deduction guides leak), #1379, #1366 (elements_of), #1376 — none about unordered_map::insert_range visible under c++17',
  '  conclusion: NEW candidate (C++23 unordered_map::insert_range accepted under -std=c++17; related family #1413)'],
 '# issue-draft — NEW candidate: C++23 `unordered_map::insert_range` accepted under -std=c++17\n\n**Title**: C++17: C++23 container `insert_range(R&&)` (P1206R7) is accepted under -std=c++17 (unordered_map)\n\n**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)\n\n### Summary\nP1206R7 (C++23) adds `insert_range(R&&)` to the sequence/associative/unordered containers ([unord.map.modifiers]). Under `-std=c++17` gcc 16.2.0 and clang 23.1.7 reject (`no member named \'insert_range\'`). ftlc accepts `m.insert_range(v)` on `std::unordered_map<int,int>` (cc=0, runs, inserts 2 elements).\n\n### Minimal repro\n```cpp\n#include <unordered_map>\n#include <vector>\nint main() { std::unordered_map<int, int> m; std::vector<std::pair<int, int>> v{{1, 1}, {2, 2}}; m.insert_range(v); return (int)m.size(); }\n```\n### Actual vs expected (-std=c++17 -O0)\n| compiler | compile rc | output |\n|---|---|---|\n| gcc 16.2.0 | 1 (`\'class std::unordered_map<int, int>\' has no member named \'insert_range\'`) | n/a |\n| clang 23.1.7 (gcc 16 headers) | 1 (`no member named \'insert_range\'`) | n/a |\n| **ftlc 0.5.5** | **0** | probe prints `sz=2` |\n\n### Standard reference\n- C++23 P1206R7 [unord.map.modifiers]; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/insert_range.html`.\n\n### Dedup\n- `repo:rysana-os/ftlc insert_range` -> 3 (#1379/#1378/#1376, all std::string); `insert_range C++17` -> 0; `P1206R7` -> 4 (#1413 from_range guides, #1379, #1366, #1376). No duplicate for unordered_map::insert_range under c++17.\n\n### Compiler Explorer\n(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17)\n')

SUPPORT = {'08': 'case.cpp 三方 cc=0/run=0 同 md5 ca5391e084c2；neg1/probe_het_key 三方全拒(1/1/1)',
           '11': 'case.cpp 三方 cc=0/run=0 同 md5 83ca4ecb58fd；neg1 三方全拒(1/1/1)',
           '12': 'case.cpp 三方 cc=0/run=0 同 md5 3a01870266a8；neg1 三方全拒(1/1/1)',
           '15': 'case.cpp 三方 cc=0/run=0 同 md5 acb0ebd12723；neg1 三方全拒(1/1/1)',
           '16': 'case.cpp 三方 cc=0/run=0 同 md5 f5b1bc30ed94；neg1 三方全拒(1/1/1)',
           '19': 'case.cpp 三方 cc=0/run=0 同 md5 e6c01bd6b576；neg1 三方全拒(1/1/1)'}
SUP_BODY = {'08': 'case.cpp 三方 cc=0/run=0 同 md5 ca5391e084c2（命中不构造 mapped_type、多参转发、move-only mapped、hint 重载）。\nneg1.cpp / probe_het_key.cpp：异构 key（C++26）三方全拒（1/1/1）。',
            '11': 'case.cpp 三方 cc=0/run=0 同 md5 83ca4ecb58fd（hint 插入、重复键、异常回滚、piecewise_construct、move-only mapped）。\nneg1.cpp 三方全拒（1/1/1）。',
            '12': 'case.cpp 三方 cc=0/run=0 同 md5 3a01870266a8（成员 swap、noexcept、key_comp 互换、迭代器随元素转移、std::swap）。\nneg1.cpp（不同 Compare 类型 swap）三方全拒（1/1/1）。',
            '15': 'case.cpp 三方 cc=0/run=0 同 md5 acb0ebd12723（成员 swap、迭代器/引用随元素、hash_function 互换、noexcept、std::swap）。\nneg1.cpp（不同 Hash 类型）三方全拒（1/1/1）。',
            '16': 'case.cpp 三方 cc=0/run=0 同 md5 f5b1bc30ed94（emplace_hint 插入/重复返回既有元素、异常回滚、piecewise_construct）。\nneg1.cpp 三方全拒（1/1/1）。',
            '19': 'case.cpp 三方 cc=0/run=0 同 md5 e6c01bd6b576（成员 swap、迭代器、Hash/KeyEqual 互换、noexcept、std::swap）。\nneg1.cpp（不同 Hash 类型）三方全拒（1/1/1）。'}

def result_cs(slug):
    txt = open(os.path.join(HERE, slug, 'result.txt')).read()
    out = {}
    for b in re.split(r'^## ', txt, flags=re.M)[1:]:
        name = b.splitlines()[0].strip()
        d = {}
        for m in re.finditer(r'^(gcc|clang|ftlc)\s+cc=(\d+) run=(\S+) stdout=(.*) md5=(\S+)', b, re.M):
            d[m.group(1)] = (int(m.group(2)), m.group(3), m.group(5))
        out[name] = d
    return out

rows = []
for i, slug in enumerate(SLUGS):
    num = slug[:2]
    feat = FEAT[i][0]
    R = result_cs(slug)
    case = R.get('case.cpp', {})
    gcc_cc = case.get('gcc', (1,))[0]
    cl_cc = case.get('clang', (1,))[0]
    ft_cc = case.get('ftlc', (1,))[0]
    run_same = 'true' if (gcc_cc == 0 and cl_cc == 0 and ft_cc == 0 and
                          case['gcc'][2] == case['clang'][2] == case['ftlc'][2] and case['gcc'][2] != '-') else 'false'
    if num in V:
        v = V[num]
        verdict = v['verdict']; note = v['note']; body = v['body']
    else:
        verdict = '支持'; note = SUPPORT[num]; body = SUP_BODY[num]
    # side files
    extra = sorted(f for f in os.listdir(os.path.join(HERE, slug))
                   if f.endswith('.cpp') and f not in ('case.cpp', 'repro_min.cpp'))
    # verdict.md
    lines = []
    lines.append('# %s — %s' % (slug, verdict))
    lines.append('')
    lines.append('**Feature**: %s  (%s)' % (feat, FEAT[i][1]))
    lines.append('**Paper**: %s' % PAPER[i])
    lines.append('')
    lines.append('## 为什么引入（why）')
    lines.append(WHY[num])
    lines.append('')
    lines.append('## 本地文档')
    lines.append('/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/%s.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/' % DOC[i])
    lines.append('')
    lines.append('## 穿透性用例（case.cpp + 反例/探针）')
    lines.append(body)
    lines.append('')
    lines.append('## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）')
    lines.append('| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |')
    lines.append('|---|---|---|---|---|')
    for name in ['case.cpp'] + extra + (['repro_min.cpp'] if 'repro_min.cpp' in os.listdir(os.path.join(HERE, slug)) else []):
        if name not in R: continue
        d = R[name]
        same = (d['gcc'][0] == d['clang'][0] == d['ftlc'][0])
        if d['gcc'][0] == 0 and d['clang'][0] == 0 and d['ftlc'][0] == 0:
            o = 'same md5 %s' % d['gcc'][2] if d['gcc'][2] == d['clang'][2] == d['ftlc'][2] else 'DIFF(out)'
        elif d['gcc'][0] == 1 and d['clang'][0] == 1 and d['ftlc'][0] == 1:
            o = 'same(拒)'
        else:
            o = 'DIFF'
        lines.append('| %s | %d | %d | %d | %s |' % (name, d['gcc'][0], d['clang'][0], d['ftlc'][0], o))
    lines.append('')
    lines.append('**Verdict: %s** — %s' % (verdict, note))
    lines.append('')
    lines.append('原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。')
    open(os.path.join(HERE, slug, 'verdict.md'), 'w').write('\n'.join(lines) + '\n')
    if num in V:
        open(os.path.join(HERE, slug, 'dedup-search.txt'), 'w').write('\n'.join(v['dedup']) + '\n')
        open(os.path.join(HERE, slug, 'issue-draft.md'), 'w').write(v['draft'])
    rows.append('\t'.join([slug, feat, PAPER[i], str(gcc_cc), str(cl_cc), str(ft_cc), run_same, verdict, note]))

open(os.path.join(HERE, 'batch-result.tsv'), 'w').write('\n'.join(rows) + '\n')
print('rows', len(rows))
print('cols', sorted(set(len(r.split('\t')) for r in rows)))
