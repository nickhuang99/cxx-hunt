<!-- doc-class: normative -->
# Official C++ support matrices — local snapshot pointer (2026-12-15)

Operator instruction: keep the three official support matrices locally in `/home/nick/diabloforum/study/official-support-matrices/` so any finding can be checked against "is this officially declared?" without re-downloading.

Snapshots (curl'd this round, HTTP 200; stored in study/ only, NOT in this git repo — the cppreference copy is 778 KB, a third-party artefact that must not enter git per Rule 39):

| File | Source | Bytes | md5 |
|---|---|---|---|
| gcc-cxx-status.html | https://gcc.gnu.org/projects/cxx-status.html | 101802 | 45d36d838c7b295f7453d96a90115898 |
| clang-cxx-status.html | https://clang.llvm.org/cxx_status.html | 80161 | 47999fdeca7fdb976fe3bc7e047878e2 |
| cppreference-compiler-support.html | https://en.cppreference.com/w/cpp/compiler_support | 778262 | 127244127459e3328e0ba47e18d7504c |
| README.md (index + code quick-reference) | local | 4457 | c23f35cdd617e3c8f7f568a136dffb86 |

Published: s3://staroceans.org/study/official-support-matrices/ (4 objects, all public-read, HTTP 200 on www.staroceans.com). The README in that directory has the per-feature quick-reference (P1814R0 / P1143R2 / P1907R1 / P0315R4 / P2582R1 / P0388R4) and the grep/scanner recipe.

## C9 snapshot-trust check (2026-12-14 03:32 CST, operator/PM requirement)

Downloading is not enough — each snapshot was compared by md5 against a fresh pull of the official page this round; all three matched byte-for-byte:

```
gcc-cxx-status.html                45d36d838c7b295f7453d96a90115898  local=live
clang-cxx-status.html              47999fdeca7fdb976fe3bc7e047878e2  local=live
cppreference-compiler-support.html 127244127459e3328e0ba47e18d7504c  local=live
```

Reproduce: curl each source URL to /tmp/live-*.html, then md5sum the local and live copies (both lines must match). The study/ README carries the same section with the full commands.
