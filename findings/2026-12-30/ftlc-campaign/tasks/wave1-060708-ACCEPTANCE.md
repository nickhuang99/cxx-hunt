# WAVE-1 seg 06/07/08 (lib-064..lib-100, 721 rows) — HP acceptance notes

| seg | batch | rows | 支持 | DIFF | 拒绝 | ftlc-unsupported |
|---|---|---|---|---|---|---|
| 06 | lib-064..075 | 240 | 229 | 10 | 1 | 0 |
| 07 | lib-076..088 | 260 | 238 | 21 | 1 | 0 |
| 08 | lib-089..100 | 221 | 204 | 12 | 3 | 2 |

HP re-ran 4 candidate repros on BOTH 0.5.5 and 0.5.6 (both reproduce), gcc 16.2.0 + clang 23.1.7 as expected:
- #1616 [class.protected]/1 bypass via static_cast<Base&> — lib-070/10 (+ lib-070/12, lib-071/16 same root)
- #1617 uses_allocator<packaged_task<R>,Alloc> missing true_type — lib-075/09
- #1618 make_error_condition ADL overload not found for is_error_condition_enum type — lib-076/01
- #1619 __cplusplus = 202302 under -std=c++11/14/17/20 (should be 201103/201402/201703/202002) — lib-081/02 (+ dup rows lib-078/09, lib-081/05, lib-082/17, lib-083/20, lib-084/01)
godbolt short links in issue bodies (verified /api/shortlinkinfo): c4h4hdeca, crx514b59, nbd7YobdE, PfrY53Ev4.

## Remaining DIFFs (all classified)
- Version-gate family (#1365/#1371/#1373/#1413–1416 and prior wave rows #1609–#1615): ~36 rows (headers/std members visible under older -std) — known family, no new issue.
- #1495-family (tuple get<T> C++14 N3421 under c++11) — lib-068/12,13 (worker says new candidate; actually same family as #1495 tuple_element; kept as note only, HP check: get<T>() is C++14 N3421 — distinct from #1495's tuple_element<int>; treat as candidate, follow-up).
- #1569-family (qualified template-id functional cast in direct-init rejected) — lib-087/01,18, lib-088/07,19 (same as cpp11-lib-batch-07 root, prior issue #1569? worker says same root as cpp11-lib-batch-07 root) — known.
- auto_ptr (docs/differences.md:35) + GC (known #1238) — ftlc-unsupported.
- 1 reject (simd) + 3 rejects (is_within_lifetime etc.) — three-way agree.
