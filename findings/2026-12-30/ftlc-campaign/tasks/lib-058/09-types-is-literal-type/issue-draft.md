# issue-draft — KNOWN (not new): N2255 `std::is_literal_type` missing in ftlc (<type_traits>)

状态：草案，**非新候选** — 同缺陷已在 cpp11-batch-01/n2255-type-traits/issue-draft.md 记录。

## Version
ftlc 0.5.5 (x64-linux) — ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)

## Command
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 /home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2/findings/2026-12-30/ftlc-campaign/tasks/lib-058/09-types-is-literal-type/repro_min.cpp -o a.out

## Expected (gcc 16.2.0 / clang 23.1.7)
-accept and run (cc=0 run=0): `std::is_literal_type<T>` (N2255, C++11 [meta.unary.prop]; deprecated C++17, removed C++20).

## Got (ftlc 0.5.5)
cc=1: use of undeclared identifier 'is_literal_type' (result.txt).

## Dedup
see dedup-search.txt.
