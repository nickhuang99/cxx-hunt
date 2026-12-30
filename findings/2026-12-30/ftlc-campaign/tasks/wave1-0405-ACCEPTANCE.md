# WAVE-1 seg 04+05 (lib-039..lib-063) — HP acceptance notes

- lib-047/08-is-scoped-enum -> #1609 https://github.com/rysana-os/ftlc/issues/1609 godbolt https://godbolt.org/z/YcqEYY396
- lib-047/09-remove-cvref -> #1610 https://github.com/rysana-os/ftlc/issues/1610 godbolt https://godbolt.org/z/nsoGYjo4W
- lib-048/03-string-view-ctor -> #1611 https://github.com/rysana-os/ftlc/issues/1611 godbolt https://godbolt.org/z/Tz6Kdfnzh
- lib-048/06-iterator-data -> #1612 https://github.com/rysana-os/ftlc/issues/1612 godbolt https://godbolt.org/z/f6MYd3voo
- lib-048/15-ranges-swap -> #1613 https://github.com/rysana-os/ftlc/issues/1613 godbolt https://godbolt.org/z/4MGTaE14Y
- lib-050/19-tuple-size -> #1614 https://github.com/rysana-os/ftlc/issues/1614 godbolt https://godbolt.org/z/vGKGvKcnT
- lib-052/03-filesystem -> #1615 https://github.com/rysana-os/ftlc/issues/1615 godbolt https://godbolt.org/z/ETj7Ye9so

## Notes
- seg 04 (lib-039..lib-050, 240 rows): 支持 230 / DIFF 6 / ftlc-unsupported 3 / 拒绝 1 — HP re-ran 7/7 DIFF cases on 0.5.5 and 0.5.6, all still DIFF (gcc=clang=1, ftlc=0).
- seg 05 (lib-051..lib-063, 260 rows): 支持 252 / DIFF 8 — 6 N2670 GC + is_literal_type (#1235) + filesystem under c++11.
- 7 new issues filed (#1609–#1615) all are missing-version-gate family (#1365/#1371/#1373 analog) on 0.5.5/0.5.6; each with godbolt short link (verified via /api/shortlinkinfo) and dedup section.
