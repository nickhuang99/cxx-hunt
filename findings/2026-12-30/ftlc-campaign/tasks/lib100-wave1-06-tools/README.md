# lib100-wave1-06-tools — driver for tasks/lib-064..lib-075 (C++11, -std=c++11 -O0)

- `cases_container.py` / `cases_io.py` / `cases_misc.py`: 174 unique pages -> 1 minimal penetrating case each (compiled+run three ways).
- `driver.py`: compile+run one source with ftlc 0.5.5 (FTLC_NOCACHE=1), gcc 16.2.0, clang 23.1.7 (gcc16 headers), -std=c++11 -O0.
- `sweep.py`: runs all 174 pages (cached in /tmp/w6/res.json), prints CC-DIFF/OUT-DIFF.
- `diff_info.py`: the 10 DIFF faces (repro_min.cpp, dedup-search.txt lines, issue-draft.md for new candidates).
- `build.py`: writes the 12 batch dirs (case.cpp/cmd.txt/result.txt/verdict.md, DIFF extras) + batch-result.tsv.

Result (2026-12-30): 240 rows = 229 支持 / 10 DIFF / 1 拒绝.
New candidates (issue-draft.md): #a protected-member-through-base-object ([class.protected], user class also repro),
#b C++14 std::get<T>(tuple/pair) leak, #c C++17 string_view/shared_mutex/scoped_lock accepted under -std=c++11,
#d uses_allocator<packaged_task> false in C++11.
