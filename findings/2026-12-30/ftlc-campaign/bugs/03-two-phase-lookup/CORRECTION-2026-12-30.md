# CORRECTION — patch #1204 DOES work on 0.5.6 (previous "unchanged" measurement was invalid)

- Earlier build (stage1-1204, 2026-12-30 ~21:00) was compiled from a source directory that had **no** 1204 hunks
  (`adl_call_` count 0): the `cp -r src src-fix1204` ran while the ftlc-upstream work tree was still on the unpatched
  branch (before `git stash pop`), and the later "re-copy" went to the same stale path pattern but the build I measured
  (`/tmp/ftlc-0.5.6/build/stage1-1204`) was the stale one. My apology — I posted a wrong conclusion as comment 8218907464.
- Clean re-test from `git archive 8258589` + `git apply p1204-056.patch` (`adl_call_` count 4), built stage1+stage2:

| case | gcc 16.2 / clang 23 | ftlc 0.5.6 plain | ftlc 0.5.6 + patch |
|---|---|---|---|
| min.cpp | `#1` | `#2` | **`#1`** |
| function_template-36.cpp | `#1` | `#2` | **`#1`** |
| function_template-40.cpp | `#1` | `#3` | **`#1`** |
| function_template-44.cpp (unqualified `f(t)` + explicit spec) | `#2` | `#3` | `#3` (still) |

- Correction posted to issue #1204 as comment 8219143715.
- Lesson (also stored to memory): verify the SOURCE of a built binary before drawing any conclusion —
  grep a patch marker (`adl_call_`) in the tree the compiler was pointed at, and check the binary itself with `strings`.

## Remaining case (function_template-44.cpp) — separate root cause
- Without the explicit specialization `template<> void f<>(A*)`, ftlc 0.5.6 and 0.5.6+patch both print `#2` (= expected), so ADL itself is fine after the patch.
- With the explicit specialization declared **after** the point of reference `g`: gcc/clang print `#2`, ftlc prints `#3` —
  i.e. the explicit specialization is attributed to the wrong primary template (or preferred over the better-match primary `#2`).
  Standard: [temp.expl.spec] — the explicit specialization belongs to the template declared before it (#1), and #2 wins the
  overload among primaries; the explicit specialization of #1 must not be chosen.
- Tracked as a separate follow-up on #1204 (not fixed by the two-phase patch).
