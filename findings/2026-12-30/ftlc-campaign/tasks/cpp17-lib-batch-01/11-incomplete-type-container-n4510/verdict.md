# 11-incomplete-type-container-n4510 — 支持

**Feature**: Minimal incomplete type support for std::forward_list, std::list, and std::vector (FTM)* — N4510
**Why introduced**: Makes the containers usable as members of a type that is still incomplete at the point of member declaration (the classic self-referential tree / PIMPL idiom), by deferring layout-dependent requirements to the point of actual use.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector.html, /container/list.html, /container/forward_list.html — incomplete type support (since C++17); ISO C++17 [vector.overview]/4, [list.overview], [forward_list.overview].

## 穿透性用例 (case.cpp)
- self-referential Node containing std::vector<Node>, std::list<Node>, std::forward_list<Node> by value (incomplete at declaration), then constructed and grown (children.emplace_back/ push_back, list push_back/emplace_back, forward_list push_front/emplace_after);
- local recursive struct Tree { int v; std::vector<Tree> kids; } used with push_back;
- Holder with vector<int>, list<int>, forward_list<int> (sizes checked via .size() except forward_list).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `10638db44189b70a6b17e0ce517a5313` |

Stdout (all three): `node t=1 c=2 c0=1/2 order=2/6 fwd=7 forest=1/1 holder=3/2/2`

**Verdict: 支持** — Self-referential (incomplete-type) members in std::vector/std::list/std::forward_list compile, run and produce identical output on all three (md5 10638db44189b70a6b17e0ce517a5313). FTM __cpp_lib_incomplete_container_elements absent from ftlc -dM (known #701); the feature itself works — noted, not a new issue.
