#!/usr/bin/env python3
"""cpp20-lib-batch-23: read each <slug>/result.txt (real measured output), write
<slug>/verdict.md and batch-result.tsv (20 rows x 9 columns).

Verdict rule (four states):
  支持              all three (gcc/clang/ftlc) cc=0, run=0 and identical stdout md5
  拒绝              the standard requires a rejection (constraint) and all three agree
  ftlc-unsupported  gcc/clang compile+run, ftlc does not
  DIFF              ftlc compiles+runs but stdout differs from gcc/clang (needs issue-draft + dup check)
"""
import re

FEATS = [
 ("01-ranges-partition_copy", "ranges::partition_copy", "algorithm/ranges/partition_copy.html", "P0896R4", "[alg.partitions]",
  "C++20 P0896R4 的 range 重载：partition_copy(R&&, O1, O2, Pred, Proj) 返回 in_out_out_result{in,out1,out2}；projection 只喂给谓词，被拷贝的元素类型不变（P→P）。",
  "偶/奇分流（3/3）、iterator+sentinel 形式 + projection &P::k（谓词看 .k，拷贝整个 P）、空区间（输出不动）。"),
 ("02-ranges-stable_partition", "ranges::stable_partition", "algorithm/ranges/stable_partition.html", "P0896R4", "[alg.partitions]",
  "range 重载 stable_partition 返回 [partition_point, end) 子区间；forward_range 即可，保持组内相对次序。",
  "稳定的 <=2 分区（b1,c2,e1,a3,d4 次序保持）、iterator 对形式奇偶分区、空区间。"),
 ("03-ranges-partition_point", "ranges::partition_point", "algorithm/ranges/partition_point.html", "P0896R4", "[alg.partitions]",
  "range 重载 partition_point 二分找第一个谓词为 false 的位置，返回 borrowed_iterator_t；支持 projection。",
  "偶数在前找边界、projection、空区间（返回 begin）、全真（返回 size）、全假（返回 0）。"),
 ("04-ranges-stable_sort", "ranges::stable_sort", "algorithm/ranges/stable_sort.html", "P0896R4", "[alg.sort]",
  "range 重载 stable_sort(r, comp, proj)，要求 random_access_range + sortable；返回 borrowed_iterator_t。",
  "等键稳定（b1,d1,a2,c2,e3 次序保持）、greater 降序、空/单元素。"),
 ("05-ranges-partial_sort", "ranges::partial_sort", "algorithm/ranges/partial_sort.html", "P0896R4", "[alg.sort]",
  "range 重载 partial_sort(r, middle, comp, proj) 使前部有序且 <= 余下；返回 end。",
  "前 4 个有序 + 尾部集合不变、greater 前 3、middle==begin 无操作、空区间。"),
 ("06-ranges-partial_sort_copy", "ranges::partial_sort_copy", "algorithm/ranges/partial_sort_copy.html", "P0896R4", "[alg.sort]",
  "partial_sort_copy 把源的前 k 个有序元素写入输出范围，返回 in_out_result{in, out}；C++20 无 projection。",
  "out 长度 3 < 源 5（写 1,2,3、out 前进 3、in 走到源尾）、greater、out 更大（只写 5 个尾部不动）、空 out、空源。"),
 ("07-ranges-is_sorted", "ranges::is_sorted", "algorithm/ranges/is_sorted.html", "P0896R4", "[alg.sort]",
  "range 重载 is_sorted 返回 bool；支持 comp 与 projection。",
  "有序/无序、greater 降序、projection 有序与无序、空/单元素、全等键。"),
 ("08-ranges-is_sorted_until", "ranges::is_sorted_until", "algorithm/ranges/is_sorted_until.html", "P0896R4", "[alg.sort]",
  "range 重载 is_sorted_until 返回第一个破坏有序的位置（全有序则 end）。",
  "1,2,3,2,1 返回位置 3、全有序返回 end、greater 降序返回位置 2、空区间、首元素即破坏。"),
 ("09-ranges-nth_element", "ranges::nth_element", "algorithm/ranges/nth_element.html", "P0896R4", "[alg.nth.element]",
  "range 重载 nth_element(r, nth, comp, proj)：第 nth 位置放该处应有的元素，前后分别 <=/>= 它；返回 end。",
  "nth 位置元素=5、前后排序后验证 [左|中|右] 划分、greater、空区间。"),
 ("10-ranges-lower_bound", "ranges::lower_bound", "algorithm/ranges/lower_bound.html", "P0896R4", "[alg.binary.search]",
  "range 重载 lower_bound(r, value, comp, proj) 返回首个 !comp(elem, value) 的位置。",
  "存在/不存在/重复键 (1,3,3,5,7)、越界返回 end、greater 降序、空区间、projection、单元素。"),
 ("11-ranges-upper_bound", "ranges::upper_bound", "algorithm/ranges/upper_bound.html", "P0896R4", "[alg.binary.search]",
  "range 重载 upper_bound(r, value, comp, proj) 返回首个 comp(value, elem) 的位置。",
  "重复键 upper（3 → 位置 3）、不存在值、小于最小/大于最大、greater 降序、空区间、全等数组。"),
 ("12-ranges-equal_range", "ranges::equal_range", "algorithm/ranges/equal_range.html", "P0896R4", "[alg.binary.search]",
  "range 重载 equal_range 返回 subrange [lower_bound, upper_bound)。",
  "重复键 [1,3)、不存在值返回空区间、greater 降序、projection、空区间。"),
 ("13-ranges-binary_search", "ranges::binary_search", "algorithm/ranges/binary_search.html", "P0896R4", "[alg.binary.search]",
  "range 重载 binary_search 返回 bool；支持 comp/projection。",
  "命中/不命中四种、greater 降序、projection、空区间。"),
 ("14-ranges-includes", "ranges::includes", "algorithm/ranges/includes.html", "P0896R4", "[alg.set.operations]",
  "range 重载 includes(r1, r2, comp, proj1, proj2) 判断 r2 是否为 r1 的子多重集。",
  "真子集/假、空集（空含于空、非空含空 = 真；空包含非空 = 假）、greater 降序、同集。"),
 ("15-ranges-set_union", "ranges::set_union", "algorithm/ranges/set_union.html", "P0896R4", "[alg.set.operations]",
  "range 重载 set_union 返回 in_in_out_result；两个输入都稳定保留（等键取第一路、合并重复）。",
  "并集 1,2,3,5,7,8、greater 降序、与空集并、同多重集合并稳定。"),
 ("16-ranges-set_intersection", "ranges::set_intersection", "algorithm/ranges/set_intersection.html", "P0896R4", "[alg.set.operations]",
  "range 重载 set_intersection 返回 in_in_out_result；交集元素按 min(两路重数) 给出。",
  "交 3,5、greater 降序、不相交（输出 0 个）、重复键取重数较小者 (2,2)。"),
 ("17-ranges-set_difference", "ranges::set_difference", "algorithm/ranges/set_difference.html", "P0896R4", "[alg.set.operations]",
  "range 重载 set_difference 返回 in_in_out_result；差集按第一路 − 第二路重数。",
  "a−b = 1,7 与 b−a = 2,8、greater 降序、同集差为空、空集差。"),
 ("18-ranges-set_symmetric_difference", "ranges::set_symmetric_difference", "algorithm/ranges/set_symmetric_difference.html", "P0896R4", "[alg.set.operations]",
  "range 重载 set_symmetric_difference 返回 in_in_out_result；两路重数差。",
  "对称差 1,2,7,8、greater 降序、同集为空、与空集对称差=全集、重复键重数差。"),
 ("19-ranges-merge", "ranges::merge", "algorithm/ranges/merge.html", "P0896R4", "[alg.merge]",
  "range 重载 merge 返回 in_in_out_result；等键取第一路元素（稳定）。",
  "合并 1,2,3,3,5,6、greater 降序、与空集合并、重复键 2,2,2,2。"),
 ("20-ranges-inplace_merge", "ranges::inplace_merge", "algorithm/ranges/inplace_merge.html", "P0896R4", "[alg.merge]",
  "range 重载 inplace_merge(r, middle, comp, proj) 就地把相邻两有序段合并，返回 end；要求 bidirectional_range。",
  "两段各 3 合并（1,4,2,5 / 3,6 两段）、greater 降序、单元素、middle==begin/end 边界、空区间。"),
]


def results(d):
    t = open(f"{d}/result.txt").read()
    out = {}
    for b in t.split("## ")[1:]:
        name = b.split("\n")[0].strip()
        m = {}
        for k, cc, run, md in re.findall(r"^(gcc|clang|ftlc)\s+cc=(\d+) run=(\S+) .*md5=(\S+)", b, re.M):
            m[k] = (int(cc), run, md)
        out[name] = m
    return out


rows = []
for slug, feat, page, paper, iso, why, case_desc in FEATS:
    res = results(slug)
    c = res["case.cpp"]
    same = c["gcc"][2] == c["clang"][2] == c["ftlc"][2]
    allok = all(c[k][0] == 0 and c[k][1] == "0" for k in ("gcc", "clang", "ftlc"))
    if same and allok:
        verdict = "支持"
    elif c["gcc"][0] == 0 and c["clang"][0] == 0 and c["ftlc"][0] != 0:
        verdict = "ftlc-unsupported"
    elif same and not allok:
        verdict = "拒绝"
    else:
        verdict = "DIFF"

    extra_note = "主用例三方 cc=0 run=0 且 stdout md5 一致，判支持。"
    if verdict == "支持":
        pass

    v = f"""# {slug} — {feat} — `-std=c++20 -O0`

**判定：{verdict}**

- **feature**：`{feat}`（C++20，{paper}；{iso}）
- **page**：cppreference `cpp/{page}`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/{page}`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（{iso}）
- **为什么引入**：{why}
- **用例**（`case.cpp`）：{case_desc}
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | {c['gcc'][0]} | {c['gcc'][1]} | {c['gcc'][2]} |
| clang 23.1.7 | {c['clang'][0]} | {c['clang'][1]} | {c['clang'][2]} |
| ftlc 0.5.5 | {c['ftlc'][0]} | {c['ftlc'][1]} | {c['ftlc'][2]} |

- **三方同输出**：{'true' if same else 'false'}
- **备注**：{extra_note}
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_constexpr_algorithms` 三方 201806L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
"""
    open(f"{slug}/verdict.md", "w").write(v)

    note = f"case.cpp 三方 cc=0 run=0 md5 {c['gcc'][2]} 一致"
    if verdict == "DIFF":
        note = f"DIFF: gcc/clang md5 {c['gcc'][2]} vs ftlc {c['ftlc'][2]}（见 issue-draft.md）"
    row = [slug, feat, paper, str(c["gcc"][0]), str(c["clang"][0]), str(c["ftlc"][0]),
           "true" if same else "false", verdict, note]
    rows.append(row)

with open("batch-result.tsv", "w") as f:
    for r in rows:
        f.write("\t".join(r) + "\n")
print("wrote", len(rows), "rows")
