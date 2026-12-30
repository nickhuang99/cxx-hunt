#!/usr/bin/env python3
"""wave1-05-report: write verdict.md for every lib-051..lib-063 slug from result.txt (real runs),
and DIFF extras (repro_min.cpp / dedup-search.txt / issue-draft.md) from the DIFF table below."""
import os, re

WT = "/home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2"
TASKS = WT + "/findings/2026-12-30/ftlc-campaign/tasks"
SHAS = "ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)"

GC_DRAFT = """# issue-draft — KNOWN (not new): N2670 GC library support missing in ftlc (<memory> [util.dynamic.safety])

状态：草案，**非新候选** — 同缺陷已在 cpp11-batch-05/n2670-gc-support/issue-draft.md 记录（dedup 0 hits，HP 待复核）。

## Version
ftlc 0.5.5 (x64-linux) — {shas}

## Command
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 {case} -o a.out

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
"""

IS_LITERAL_DRAFT = """# issue-draft — KNOWN (not new): N2255 `std::is_literal_type` missing in ftlc (<type_traits>)

状态：草案，**非新候选** — 同缺陷已在 cpp11-batch-01/n2255-type-traits/issue-draft.md 记录。

## Version
ftlc 0.5.5 (x64-linux) — {shas}

## Command
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 {case} -o a.out

## Expected (gcc 16.2.0 / clang 23.1.7)
-accept and run (cc=0 run=0): `std::is_literal_type<T>` (N2255, C++11 [meta.unary.prop]; deprecated C++17, removed C++20).

## Got (ftlc 0.5.5)
cc=1: use of undeclared identifier 'is_literal_type' (result.txt).

## Dedup
see dedup-search.txt.
"""

FS_DRAFT = """# issue-draft — NEW candidate: `<filesystem>` / `std::filesystem` accepted under -std=c++11

**Title**: C++11: `<filesystem>` / `std::filesystem` (C++17, P0218R1) is accepted under -std=c++11

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++11 -O0` (FTLC_NOCACHE=1)
**Binary**: {shas}

### Summary
`std::filesystem` is C++17 ([fs], P0218R1). Under `-std=c++11` gcc 16.2.0 and clang 23.1.7 reject `<filesystem>`
(`'std::filesystem' has not been declared` / `no member named 'filesystem' in namespace 'std'`). ftlc accepts
`std::filesystem::path` and runs it (cc=0, run=0, prints `b` from `path("/a/b").filename().string()`) — a missing
version gate on the filesystem header/namespace entities, same family as #1371/#1373 (which cover other features).

### Minimal repro
```cpp
#include <filesystem>
#include <iostream>
int main() { std::filesystem::path p("/a/b"); std::cout << p.filename().string() << "\\n"; return 0; }
```
### Actual vs expected (-std=c++11 -O0)
| compiler | compile rc | run rc | output |
|---|---|---|---|
| gcc 16.2.0 | 1 (`'std::filesystem' has not been declared; did you mean 'std::system'?`) | n/a | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no member named 'filesystem' in namespace 'std'`) | n/a | n/a |
| **ftlc 0.5.5** | **0** | 0 | `b` |

### Standard reference
- C++17 [fs], P0218R1; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html`, `.../filesystem/path.html`.

### Dedup (GitHub search API, 2026-12-30, repo:rysana-os/ftlc is:issue)
- `filesystem` → 29 (top: #1364 filesystem_error noexcept, #817 last_write_time, #1136 char8_t path, #66 -Winclude header, #242 directory_iterator) — none about `<filesystem>` being accepted under -std=c++11.
- `"filesystem" C++11` → 3 (#66, #336, #242) none match.
- `"<filesystem>" in:title` → 16 none about version gate.
- `"std::filesystem" -std=c++11` → 2 (#336, #242) none match.
See dedup-search.txt.

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++11)
"""

DIFF = {
 "lib-051/07-memory-gc-declare-reachable": ("known_n2670", "N2670 GC library support 缺失：ftlc <memory> 无 declare_reachable（gcc/clang cc=0 run=0）→ 已知（cpp11-batch-05/n2670-gc-support issue-draft，非新候选）"),
 "lib-051/08-memory-gc-undeclare-reachable": ("known_n2670", "N2670：ftlc 无 declare_reachable/undeclare_reachable（gcc/clang cc=0 run=0）→ 已知 N2670（cpp11-batch-05）"),
 "lib-051/09-memory-gc-declare-no-pointers": ("known_n2670", "N2670：ftlc 无 declare_no_pointers（gcc/clang cc=0 run=0）→ 已知 N2670"),
 "lib-051/10-memory-gc-undeclare-no-pointers": ("known_n2670", "N2670：ftlc 无 undeclare_no_pointers（gcc/clang cc=0 run=0）→ 已知 N2670"),
 "lib-051/11-memory-gc-pointer-safety": ("known_n2670", "N2670：ftlc 无 std::pointer_safety（gcc/clang cc=0 run=0）→ 已知 N2670"),
 "lib-051/12-memory-gc-get-pointer-safety": ("known_n2670", "N2670：ftlc 无 std::get_pointer_safety/pointer_safety（gcc/clang cc=0 run=0）→ 已知 N2670"),
 "lib-052/03-filesystem": ("new_fs", "ftlc 在 -std=c++11 下接受 <filesystem>/std::filesystem（C++17 P0218R1），gcc/clang 拒(1/1) ftlc 接受(0 run=0 输出 b) → 版本门缺失，新候选（查重 0 命中同面，见 dedup-search.txt / issue-draft.md）"),
 "lib-058/09-types-is-literal-type": ("known_is_literal", "ftlc 无 std::is_literal_type（N2255 C++11 特征；gcc/clang cc=0 run=0）→ 已知（cpp11-batch-01/n2255-type-traits issue-draft，非新候选）"),
}

DEDUP = {
 "known_n2670": """# dedup-search — {slug}  (own GitHub search NOT re-run this round; prior campaign record reused)
# prior record (same defect): findings/2026-12-30/ftlc-campaign/tasks/cpp11-batch-05/n2670-gc-support/{issue-draft.md,dedup.txt}
#   "Garbage Collection and Reachability-Based Leak Detection (library support)" N2670 -> ftlc cc=1, gcc/clang cc=0 run=0
#   dedup: 5 keywords 0 hits (per cpp11-batch-05/n2670-gc-support/dedup.txt)
# conclusion: known N2670 (already drafted in cpp11-batch-05) — NOT a new candidate; no new issue-draft needed beyond the pointer.
""",
 "known_is_literal": """# dedup-search — {slug}  (own GitHub search NOT re-run this round; prior campaign record reused)
# prior record (same defect): findings/2026-12-30/ftlc-campaign/tasks/cpp11-batch-01/n2255-type-traits/issue-draft.md
#   std::is_literal_type<int> (N2255 C++11 type trait) -> gcc/clang cc=0 run=0, ftlc cc=1 use of undeclared identifier 'is_literal_type'
# conclusion: known N2255 draft (cpp11-batch-01) — NOT a new candidate.
""",
 "new_fs": """# dedup search — {slug}  (GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, per_page=15)
Q `filesystem` -> total 29; top: #1364 (filesystem_error copy ctor not noexcept), #817 (last_write_time EOVERFLOW), #1136 (char8_t path), #1078, #1053, #507, #336, #540, #506, #66 (-Winclude ignores unused C++17/20/23 headers incl <filesystem>), #1408, #839, #913, #1191, #242 — none about <filesystem> accepted under -std=c++11
Q `"filesystem" C++11` -> total 3: #66 (-Winclude warning only), #336 (x64-windows absolute path), #242 (directory_iterator ranges, closed) — none match
Q `"<filesystem>" in:title` -> total 16: same set (all functional/behavior bugs), none about the -std=c++11 version gate
Q `"std::filesystem" -std=c++11` -> total 2: #336, #242 — none match
related family: #1371/#1373 (version-gate leaks for other C++17/20/23 features) — different entities
conclusion: NEW candidate — <filesystem>/std::filesystem visible under -std=c++11 (0 hits on this face)
""",
}

def parse_result(path):
    t = open(path).read()
    d = {}
    m = re.search(r"ftlc_cc=(\d+) gcc_cc=(\d+) clang_cc=(\d+)", t)
    d["fc"], d["gc"], d["clc"] = m.groups()
    m = re.search(r"gcc_run=(\S+) clang_run=(\S+) ftlc_run=(\S+)", t)
    d["gr"], d["clr"], d["fr"] = m.groups()
    md = dict(re.findall(r"md5_(gcc|clang|ftlc)=(\S+)", t))
    d["md"] = md
    v = re.search(r"^verdict=(\S+)", t, re.M).group(1)
    d["verdict"] = v
    return d

def first_err(path):
    t = open(path).read()
    m = re.search(r"error[^\n]*", t)
    return m.group(0)[:220] if m else ""

for b in ["lib-%03d" % i for i in range(51, 64)]:
    bd = os.path.join(TASKS, b)
    rows = {}
    for line in open(os.path.join(bd, "batch-result.tsv")):
        p = line.rstrip("\n").split("\t")
        if len(p) >= 9:
            rows[p[1]] = p
    for slug in sorted(d for d in os.listdir(bd) if os.path.isdir(os.path.join(bd, d)) and d[:2].isdigit()):
        d = os.path.join(bd, slug)
        rp = os.path.join(d, "result.txt")
        if not os.path.exists(rp):
            continue
        r = parse_result(rp)
        page = open(os.path.join(d, "page.txt")).read().strip() if os.path.exists(os.path.join(d, "page.txt")) else slug
        pagelocal = "/mnt/sda3/diabloforum/cpp-20250209/en/cpp/" + page.replace(" ", "_") + ".html"
        note = rows.get(slug, ["", "", "", "", "", "", "", "", ""])[8]
        key = f"{b}/{slug}"
        verdict = r["verdict"]
        md = r["md"]
        lines = []
        lines.append("# %s — %s" % (slug, verdict))
        lines.append("")
        lines.append("- page: `%s`  (local mirror `%s`, no cppreference.org access)" % (page, pagelocal))
        lines.append("- std: `-std=c++11 -O0`; %s" % SHAS)
        lines.append("- three-way compile rc (gcc/clang/ftlc): %s/%s/%s; run rc: %s/%s/%s; stdout md5: gcc=%s clang=%s ftlc=%s" % (
            r["gc"], r["clc"], r["fc"], r["gr"], r["clr"], r["fr"], md.get("gcc"), md.get("clang"), md.get("ftlc")))
        lines.append("")
        lines.append("## Verdict: %s" % verdict)
        lines.append(note)
        lines.append("")
        if verdict == "支持":
            lines.append("三方均编译成功并运行，stdout 逐字节一致 (md5 %s)。case.cpp 为穿透性用法（典型用法 + 边界/返回码断言）。" % md.get("gcc"))
        elif verdict == "拒绝":
            lines.append("三方同拒 (cc %s/%s/%s)，符合 c++11：%s" % (r["gc"], r["clc"], r["fc"], first_err(rp)))
        else:
            lines.append("DIFF：%s" % note)
            lines.append("")
            lines.append("- gcc stderr: %s" % (first_err(rp) or "-"))
            lines.append("- 详见 repro_min.cpp / dedup-search.txt / issue-draft.md")
        lines.append("")
        lines.append("原始矩阵: result.txt；命令: cmd.txt；用例: case.cpp")
        open(os.path.join(d, "verdict.md"), "w").write("\n".join(lines) + "\n")
        if key in DIFF:
            kind, _ = DIFF[key]
            src = open(os.path.join(d, "case.cpp")).read()
            open(os.path.join(d, "repro_min.cpp"), "w").write(src)
            open(os.path.join(d, "dedup-search.txt"), "w").write(DEDUP[kind].replace("{slug}", slug))
            if kind == "new_fs":
                draft = FS_DRAFT.replace("{shas}", SHAS)
            elif kind == "known_n2670":
                draft = GC_DRAFT.replace("{shas}", SHAS).replace("{case}", os.path.join(d, "repro_min.cpp"))
            else:
                draft = IS_LITERAL_DRAFT.replace("{shas}", SHAS).replace("{case}", os.path.join(d, "repro_min.cpp"))
            open(os.path.join(d, "issue-draft.md"), "w").write(draft)
print("reports written")
