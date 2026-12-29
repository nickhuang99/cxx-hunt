# issue-draft: ftlc accepts [[fallthrough]] outside a switch statement (ill-formed per [dcl.attr.fallthrough])

**Status**: DRAFT for HP review — NOT submitted.
**Version**: ftlc 0.5.5 (x64-linux), binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, source HEAD 04df8fc49ed8 (GitHub master checked 2026-12-30: 04df8fc49ed8).
**Host**: nick-HP, Linux 5.15.0-185-generic.

**Command**:

```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 min.cpp -o a.out
```

**Minimal repro** (`min/min.cpp`):

```cpp
int main(){ [[fallthrough]]; return 0; }
```

**Expected**: rejected — [dcl.attr.fallthrough]/1 (/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.fallthrough.html):
"A fallthrough statement may only appear within an enclosing switch statement ([stmt.switch]). The next statement that would be executed after a fallthrough statement shall be a labeled statement whose label is a case label or default label for the same switch statement ... The program is ill-formed if there is no such statement."
gcc 16.2.0: rc=1 `error: invalid use of attribute 'fallthrough'`
clang 23.1.7: rc=1 `error: fallthrough annotation is outside switch statement`
(same under -std=c++23)

**Got**: ftlc rc=0, no diagnostic, program runs rc=0.
Also accepted by ftlc: `switch(1){ case 1: [[fallthrough]]; break; case 2: break; }` (no following case label; clang rejects "does not directly precede switch label", gcc warns) and `[[fallthrough]] int f(){return 1;}` (clang rejects "cannot be applied to a declaration", gcc warns).

**Why this looks like a bug**: [dcl.attr.fallthrough] makes out-of-switch placement ill-formed (mandatory diagnostic), not "ignored attribute"; docs/differences.md has no entry. ftlc appears to accept [[fallthrough]] as a generic attribute without position validation.

**GitHub duplicate search** (2026-12-30, api.github.com/search/issues, repo:rysana-os/ftlc):
- `fallthrough in:title` → 0
- `fallthrough+outside in:title` → 0
- `attribute+validation` → 1 hit, #1011 (unrelated, wstring::replace)
- `reject+ill-formed+attribute` → 0
No existing issue found.
