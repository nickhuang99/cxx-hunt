# Known issue — slide_view over a non-common forward base falsely models common_range (open #1522)

**Status**: known, **no new issue**. GitHub open issue rysana-os/ftlc#1522
("C++23: slide_view, adjacent_view and adjacent_transform_view falsely model common_range for a non-common forward base").

**Repro (`min/probe_common_range.cpp`)** — slide_view over a non-common forward range:
| compiler | compile rc | stdout |
|---|---|---|
| gcc 16.2.0 | 0 | `common=0 senti_is_iter=0` |
| clang 23.1.7 (libstdc++ 16.2.0 headers) | 0 | `common=0 senti_is_iter=0` |
| **ftlc 0.5.5** | 0 | `common=1 senti_is_iter=1` |

`slide_view::end()` in ftlc always returns `__slide_it` (ranges.hpp:1591-1620, no sentinel type), so the
`slide_view::sentinel::operator==` documented on the cppreference page
(`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/slide_view/sentinel/operator_cmp.html`) has no counterpart in ftlc;
the comparison is silently the iterator one. The `case.cpp` itself (legitimate iterator==sentinel comparisons) is 3-way
identical (cc=0/run=0, md5 equal) — the DIFF is the model trait.
