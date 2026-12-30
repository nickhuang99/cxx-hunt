# issue-draft — KNOWN (not new): N2670 GC library support missing in ftlc (<memory> [util.dynamic.safety])

状态：草案，**非新候选** — 同缺陷已在 cpp11-batch-05/n2670-gc-support/issue-draft.md 记录（dedup 0 hits，HP 待复核）。

## Version
ftlc 0.5.5 (x64-linux) — ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)

## Command
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 /home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2/findings/2026-12-30/ftlc-campaign/tasks/lib-051/10-memory-gc-undeclare-no-pointers/repro_min.cpp -o a.out

## Expected (gcc 16.2.0 / clang 23.1.7)
-accept and run (cc=0 run=0): C++11 [util.dynamic.safety] `<memory>` declares `std::pointer_safety`,
`std::get_pointer_safety`, `std::declare_reachable`, `std::undeclare_reachable`,
`std::declare_no_pointers`, `std::undeclare_no_pointers`; non-GC implementations provide no-op definitions
(libstdc++ does: .see ../cpp11-batch-05/n2670-gc-support/issue-draft.md).

## Got (ftlc 0.5.5)
cc=1: `<memory>` does not declare these names (see result.txt: use of undeclared identifier).

## Dedup
see dedup-search.txt — prior run cpp11-batch-05/n2670-gc-support recorded GitHub search 5 keywords 0 hits;
same page family (all six [util.dynamic.safety] members appear in lib-051 07-12).
