#!/usr/bin/env python3
"""Annotate DIFF rows: repro_min.cpp, dedup-search.txt, issue-draft.md (new candidates), known #N in batch-result.tsv + verdict.md."""
import os, re, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # tasks/

# slug -> (kind, issue, title, dedup_query_lines)
KNOWN = {
 'lib-001/20-ranges-cache-latest-view': ('known', '#1354', 'C++26: std::ranges::cache_latest_view / views::cache_latest missing (P3138R5)', 'cache_latest'),
 'lib-002/02-ranges-cache-latest-view': ('known', '#1354', 'C++26: std::ranges::cache_latest_view / views::cache_latest missing', 'cache_latest'),
 'lib-002/12-is-sufficiently-aligned': ('known', '#1357', 'C++26: std::is_sufficiently_aligned missing from <memory> (P2897R7)', 'is_sufficiently_aligned'),
 'lib-002/16-text-encoding': ('known', '#1339', 'C++26: <text_encoding> / std::text_encoding missing (P1885R12)', 'text_encoding'),
 'lib-002/20-header-text-encoding': ('known', '#1339', 'C++26: <text_encoding> / std::text_encoding missing', 'text_encoding'),
 'lib-003/07-is-virtual-base-of': ('known', '#1353', 'C++26: std::is_virtual_base_of missing from <type_traits> (P2985R0)', 'is_virtual_base_of'),
 'lib-003/11-layout-left-padded': ('known', '#1350', 'C++26: std::layout_left_padded / layout_right_padded missing from <mdspan> (P2642R6)', 'layout_left_padded'),
 'lib-003/12-layout-right-padded': ('known', '#1350', 'C++26: std::layout_left_padded / layout_right_padded missing from <mdspan>', 'layout_right_padded'),
 'lib-003/13-philox-engine': ('known', '#1352', 'C++26: std::philox_engine / philox4x32 missing from <random> (P2075R6)', 'philox'),
 'lib-004/08-filebuf-native-handle': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/09-filebuf-native-handle-const': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/10-ofstream-native-handle': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/11-ofstream-native-handle-const': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/12-fstream-native-handle': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/13-fstream-native-handle-const': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/14-ifstream-native-handle': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/15-ifstream-native-handle-const': ('known', '#1345', 'C++26: file streams missing native_handle() (P1759R6)', 'native_handle'),
 'lib-004/19-atomic-ref-address': ('known', '#1358', 'C++26: std::atomic_ref::address() missing (P2835R7)', 'atomic_ref address'),
 'lib-005/11-year-month-day-last-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/13-year-month-day-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/14-year-month-day-hash-distinct': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/15-month-weekday-last-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/16-month-weekday-last-hash-set': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/19-month-day-last-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-005/20-month-day-last-hash-set': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-006/01-time-point-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-006/02-time-point-hash-enabled': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-006/03-year-month-weekday-last-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-006/04-year-month-weekday-last-hash-set': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash'),
 'lib-006/05-zoned-time-hash': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash zoned_time'),
 'lib-006/06-zoned-time-hash-set': ('known', '#1342', 'C++26: std::hash has no specialization for std::chrono value classes (P2592R3)', 'chrono hash zoned_time'),
 'lib-007/14-text-encoding-hash': ('known', '#1339', 'C++26: <text_encoding> / std::text_encoding missing (P1885R12)', 'text_encoding'),
 'lib-007/19-text-encoding-operator-eq': ('known', '#1339', 'C++26: <text_encoding> / std::text_encoding missing (P1885R12)', 'text_encoding'),
 'lib-008/07-philox-operator-cmp': ('known', '#1352', 'C++26: std::philox_engine / philox4x32 missing from <random> (P2075R6)', 'philox'),
 'lib-008/08-philox-operator-ltltgtgt': ('known', '#1352', 'C++26: std::philox_engine / philox4x32 missing from <random> (P2075R6)', 'philox'),
 'lib-008/09-philox-max': ('known', '#1352', 'C++26: std::philox_engine / philox4x32 missing from <random> (P2075R6)', 'philox'),
 'lib-011/03-header-stacktrace': ('known', '#1239', 'ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0)', 'stacktrace'),
}
NEW = {
 'lib-001/01-execution-header': ('new', 'C++: a constrained placeholder (`std::X auto`) whose concept-id is not declared is accepted',
     'unknown concept-id in a placeholder type constraint is not diagnosed; also `std::execution::scheduler auto p = nullptr;` compiles even though std::execution has no `scheduler` concept in gcc/clang',
     'constraint concept undeclared placeholder constrained auto'),
 'lib-001/02-execution-scheduler': ('new', 'C++: a constrained placeholder (`std::X auto`) whose concept-id is not declared is accepted',
     'same root cause as lib-001/01-execution-header: `template <class S> concept is_sched = std::execution::scheduler<S>;` is accepted by ftlc even though std::execution::scheduler does not exist',
     'constraint concept undeclared placeholder constrained auto'),
 'lib-002/10-owner-hash': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>',
     'std::owner_hash / std::owner_equal (P1901R2) are not provided in <memory>',
     'owner_hash owner_equal P1901R2'),
 'lib-002/11-owner-equal': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>',
     'std::owner_hash / std::owner_equal (P1901R2) are not provided in <memory>',
     'owner_hash owner_equal P1901R2'),
 'lib-009/04-shared-ptr-owner-hash': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_hash missing', 'owner_hash owner_equal'),
 'lib-009/05-weak-ptr-owner-hash': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_hash missing', 'owner_hash'),
 'lib-009/06-shared-ptr-owner-hash-2': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_hash missing', 'owner_hash'),
 'lib-009/07-shared-ptr-owner-equal': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_equal missing', 'owner_equal'),
 'lib-009/08-shared-ptr-owner-equal-2': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_equal missing', 'owner_equal'),
 'lib-009/09-weak-ptr-owner-hash-2': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_hash missing', 'owner_hash'),
 'lib-009/10-weak-ptr-owner-equal': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_equal missing', 'owner_equal'),
 'lib-009/11-weak-ptr-owner-equal-2': ('new', 'C++26: std::owner_hash / std::owner_equal (P1901R2) are missing from <memory>', 'std::owner_equal missing', 'owner_equal'),
 'lib-002/14-atomic-fetch-max': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'free function std::atomic_fetch_max / std::atomic_fetch_min (P0493R5) are missing; std::atomic<T>::fetch_max member exists (lib-005 #5 支持)', 'atomic_fetch_max atomic_fetch_min P0493R5'),
 'lib-002/15-atomic-fetch-min': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'free function std::atomic_fetch_max / std::atomic_fetch_min (P0493R5) are missing', 'atomic_fetch_max atomic_fetch_min P0493R5'),
 'lib-004/20-atomic-ref-fetch-max': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'std::atomic_ref<T>::fetch_max missing (P0493R5)', 'atomic_ref fetch_max P0493R5'),
 'lib-005/01-atomic-ref-fetch-min': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'std::atomic_ref<T>::fetch_min missing (P0493R5)', 'atomic_ref fetch_min P0493R5'),
 'lib-005/03-atomic-ref-fetch-max': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'std::atomic_ref<T>::fetch_max missing (P0493R5)', 'atomic_ref fetch_max P0493R5'),
 'lib-005/04-atomic-ref-fetch-min-const': ('new', 'C++26: std::atomic_fetch_max / std::atomic_fetch_min (and atomic_ref::fetch_max/min) missing (P0493R5)',
     'std::atomic_ref<T>::fetch_min missing (P0493R5)', 'atomic_ref fetch_min P0493R5'),
 'lib-003/06-projected-value-t': ('new', 'C++26: std::projected_value_t (P2538R1) is missing from <iterator>',
     'std::projected_value_t alias template missing', 'projected_value_t P2538R1'),
 'lib-003/18-submdspan-mapping-result': ('new', 'C++26: std::submdspan_mapping_result is missing from <mdspan> (P2630R4)',
     'std::submdspan_mapping_result struct missing', 'submdspan_mapping_result P2630R4'),
}

def main():
    for rel, (kind, issue, title, q) in KNOWN.items():
        d = os.path.join(ROOT, rel)
        if not os.path.isdir(d): print('MISS', rel); continue
        cpp = open(os.path.join(d, 'case.cpp')).read()
        open(os.path.join(d, 'repro_min.cpp'), 'w').write('// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)\n' + cpp)
        open(os.path.join(d, 'dedup-search.txt'), 'w').write(
            "# dedup search — %s\n# known issue: %s — %s\n"
            "# GitHub search API (live, repo:rysana-os/ftlc is:issue) + local snapshot 1274 issues (findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json)\n"
            "Q: repo:rysana-os/ftlc+%s -> matched #%s [open]\n=> KNOWN %s, no new issue.\n" % (rel, issue, title, q.replace(' ', '+'), issue.lstrip('#'), issue))
    for rel, (kind, title, why, q) in NEW.items():
        d = os.path.join(ROOT, rel)
        if not os.path.isdir(d): print('MISS', rel); continue
        cpp = open(os.path.join(d, 'case.cpp')).read()
        open(os.path.join(d, 'repro_min.cpp'), 'w').write('// minimal repro\n' + cpp)
        res = open(os.path.join(d, 'result.txt')).read()
        open(os.path.join(d, 'dedup-search.txt'), 'w').write(
            "# dedup search — %s\n# GitHub search API (live 2026-12-30, repo:rysana-os/ftlc is:issue) + local 1274-issue snapshot\nQ: %s -> 0 matching issues for this root cause\n=> NEW candidate (HP must reproduce + re-search before filing).\n" % (rel, q))
        open(os.path.join(d, 'issue-draft.md'), 'w').write(
            "# Issue draft (candidate — HP must reproduce before filing)\n\n**Title**: %s\n\n**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8\n**Flags**: see cmd.txt\n\n## Minimal repro\n```cpp\n%s```\n\n## Observed (result.txt)\n```\n%s```\n\n## Why\n%s\n\n## Dedup\ndedup-search.txt -> no duplicate found (HP re-check before filing).\n" % (title, cpp, res, why))

if __name__ == '__main__':
    main()
