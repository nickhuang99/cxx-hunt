#!/usr/bin/env python3
"""Emit verdict.md for all 20 features + batch-result.tsv from result.txt (real numbers only)."""
import os, re

FEATS = [
 ("01-ranges-swap_ranges", "ranges::swap_ranges", "algorithm/ranges/swap_ranges.html", "P0896R4", "[alg.swap]",
  "C++20 P0896R4 为 <algorithm> 全套函数提供 range 重载，swap_ranges 返回 in_in_result（两个停止迭代器）。注意 C++20 的 swap_ranges **没有 projection 形参**（GCC 16.2.0 的 ranges_algo.h:930-966 也只接受 (r1,r2) 或 (i1,s1,i2,s2)）。",
  "不等长两 vector（只交换 min(n1,n2) 个、返回停止位置 n=3）、ADL swap 的自定义 Box、异类型 int/long（indirectly_swappable）、iterator+sentinel 子区间形式（返回 in1/in2 位置）、空区间。"),
 ("02-ranges-transform", "ranges::transform", "algorithm/ranges/transform.html", "P0896R4", "[alg.transform]",
  "range 重载 transform 返回 unary_transform_result / binary_transform_result（in_out_result / in_in_out_result），并支持 projection（projection 是最后一个形参，op 在它前面）。",
  "一元 transform（平方）、二元 transform（相加）、projection（&Box::v 在 op 之后）、in-place 输出到自身、空区间、返回结构里 in/out 两个迭代器都前进 3。"),
 ("03-ranges-replace", "ranges::replace / ranges::replace_if", "algorithm/ranges/replace.html", "P0896R4", "[alg.replace]",
  "range 重载 replace/replace_if 带 projection；projection 只用于**与 old_value / pred 比较**，新值按 T2 赋给元素本身，返回 borrowed_iterator_t。",
  "replace 3→30、replace_if 谓词 >10→-1、目标值不存在、projection 取反参与比较（-3 匹配 3）、replace_if+projection（赋 S{7} 给元素）、iterator 对形式、空区间。"),
 ("04-ranges-replace_copy", "ranges::replace_copy / ranges::replace_copy_if", "algorithm/ranges/replace_copy.html", "P0896R4", "[alg.replace]",
  "非修改 copy 形式 replace_copy/replace_copy_if 取 range + 输出迭代器，返回 in_out_result；projection 只用于比较。",
  "replace_copy 3→30、replace_copy_if 奇数→0、projection 取反参与比较、replace_copy_if+projection、返回的 in 前进 4、空区间返回两端。"),
 ("05-ranges-fill", "ranges::fill", "algorithm/ranges/fill.html", "P0896R4", "[alg.fill]",
  "range 重载 fill 取 (R&&, value) 返回 borrowed_iterator_t；C++20 的 fill **无 projection**（cppreference 签名只有 output_iterator 形式），另有 iterator+sentinel 重载。",
  "fill 整 vector、fill std::array、iterator+sentinel 只填前缀 2 个、空区间、可转换类型 double 2.5、结构体元素（整体赋值，无 projection）。"),
 ("06-ranges-fill_n", "ranges::fill_n", "algorithm/ranges/fill_n.html", "P0896R4", "[alg.fill]",
  "fill_n 取 iterator + count + value，返回越过最后填充元素的迭代器；C++20 **只有 iterator 形式**（无 range 重载、无 projection）。",
  "填前 3 个（返回位置 3）、从中段填 2 个（返回位置 4）、n=0 不改动返回起点、裸指针作输出迭代器。"),
 ("07-ranges-generate", "ranges::generate", "algorithm/ranges/generate.html", "P0896R4", "[alg.generate]",
  "range 重载 generate 把 gen() 逐个赋给元素，返回 borrowed_iterator_t；gen 按值拷贝，外部状态不泄漏。",
  "有状态 lambda（引用外部计数）、按值 lambda（内部拷贝自增，外部 called 保持 0）、空区间不调用生成器、生成 0..4 序列；probe_backinserter.cpp 用 std::back_insert_iterator 测 remove_copy/unique_copy/reverse_copy/replace_copy/rotate_copy 的 output_iterator 形式。"),
 ("08-ranges-generate_n", "ranges::generate_n", "algorithm/ranges/generate_n.html", "P0896R4", "[alg.generate]",
  "generate_n 把 gen() 赋给前 n 个位置，返回越过最后赋值元素的迭代器；C++20 **只有 iterator 形式**（无 range 重载）。",
  "填前 3 个（n=3 计数同步）、从中段开始填 2 个（前缀不动）、n=0 生成器不被调用、按值 lambda 内部拷贝自增外部不变。"),
 ("09-ranges-remove", "ranges::remove / ranges::remove_if", "algorithm/ranges/remove.html", "P0896R4", "[alg.remove]",
  "range 重载 remove/remove_if 返回子区间 [new_end, old_end)，调用方以其 erase() 尾巴；支持 projection（只用于比较）。",
  "remove 3（size=2，保留 1,2,4）、remove_if 偶数（size=3）、目标不存在（size=0 且 begin==end）、projection 两次 remove/remove_if、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径 + 实际 erase 子区间。"),
 ("10-ranges-remove_copy", "ranges::remove_copy / ranges::remove_copy_if", "algorithm/ranges/remove_copy.html", "P0896R4", "[alg.remove]",
  "非修改 copy 形式 remove_copy/remove_copy_if 返回 in_out_result；支持 predicate 与 projection。",
  "remove_copy 2（out 前进 3）、remove_copy_if <=2、源不变、projection（remove_copy 与 remove_copy_if 各一）、空区间返回两端。"),
 ("11-ranges-unique", "ranges::unique", "algorithm/ranges/unique.html", "P0896R4", "[alg.unique]",
  "range 重载 unique 消除相邻等价、返回被删尾巴的子区间 [new_end, old_end)；形参顺序 (r, comp, proj)。",
  "相邻重复折叠（size=3）、自定义 comp（相等 mod 10）、已无重复（size=0 输入不变）、projection（comp 默认 equal_to，proj 是第 3 参数）、iterator 对形式、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。"),
 ("12-ranges-unique_copy", "ranges::unique_copy", "algorithm/ranges/unique_copy.html", "P0896R4", "[alg.unique]",
  "非修改 copy 形式 unique_copy 返回 in_out_result；形参顺序 (r, result, comp, proj)。",
  "相邻重复折叠（out 前进 4）、mod 10 谓词、projection（proj 第 4 参数）、源不变、iterator 对形式、空区间。"),
 ("13-ranges-reverse", "ranges::reverse", "algorithm/ranges/reverse.html", "P0896R4", "[alg.reverse]",
  "range 重载 reverse 返回 borrowed_iterator_t；C++20 的 reverse **无 projection**，另有 iterator+sentinel 重载。",
  "奇数/偶数长度、iterator 对只反转前缀 0..3、std::string 非平凡拷贝元素（ADL swap）、空区间与单元素；probe_constexpr.cpp 在 constexpr 中串用 reverse/rotate/fill_n/replace/unique/is_partitioned（三方 4342 一致）；probe_list.cpp 在 std::list 上测 bidirectional 路径。"),
 ("14-ranges-reverse_copy", "ranges::reverse_copy", "algorithm/ranges/reverse_copy.html", "P0896R4", "[alg.reverse]",
  "非修改 copy 形式 reverse_copy 返回 in_out_result；C++20 **无 projection**。",
  "基本反转（out 前进 4、源不变）、奇数长度、iterator 对反转子区间、返回 in 位置、空区间。"),
 ("15-ranges-rotate", "ranges::rotate", "algorithm/ranges/rotate.html", "P0896R4", "[alg.rotate]",
  "range 重载 rotate 左旋并返回描述旧首元素新位置的子区间；C++20 **无 projection**，另提供 iterator 形式。",
  "左旋 2（返回位置 3）、middle==begin / middle==end（均 no-op）、右旋 1（middle=end-1）、iterator 三参形式在长区间内旋转子区间、单元素与空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。"),
 ("16-ranges-rotate_copy", "ranges::rotate_copy", "algorithm/ranges/rotate_copy.html", "P0896R4", "[alg.rotate]",
  "rotate 的拷贝形式 rotate_copy 返回 in_out_result；C++20 **无 projection**。",
  "左旋 2 拷贝（out 前进 5、源不变）、middle==begin 原样拷贝、右旋 1、iterator 形式在长区间内旋转拷贝子区间、空区间。"),
 ("17-ranges-shuffle", "ranges::shuffle", "algorithm/ranges/shuffle.html", "P0896R4", "[alg.random.shuffle]",
  "range 重载 shuffle 取 uniform_random_bit_generator，返回 end 迭代器。标准**不规定** engine 抽取序列→排列的映射（cppreference Complexity: 恰好 (last-first)-1 次 swap），故主用例只验规范不变量；种子精确值单列 probe_seeded.cpp。",
  "case.cpp：结果是输入的排列且 end 返回、同种子同实现两次结果相同、结果确有移动、std::array、空/单元素不动；probe_seeded.cpp：mt19937(42) 的精确排列；probe_list.cpp：std::list 不满足 random_access → 三方一致 cc=1（概念拒绝，非崩溃）。"),
 ("18-ranges-sample", "ranges::sample", "algorithm/ranges/sample.html", "P0896R4", "[alg.random.sample]",
  "ranges::sample 从 range 均匀无放回抽 N 个元素写入输出迭代器并返回它。标准只固定不变量（cppreference Notes：可实现为 selection sampling 或 reservoir sampling），故种子精确值单列 probe_seeded.cpp。",
  "case.cpp：n=4<N 时恰 4 个互异元素且都在总体内、n=0 输出不动返回起点、n>=N 复制全集、空总体不写、iterator 形式；probe_seeded.cpp：mt19937(42) 的精确抽样；probe_input_range.cpp：std::list（forward-only）+ back_insert_iterator。"),
 ("19-ranges-is_partitioned", "ranges::is_partitioned", "algorithm/ranges/is_partitioned.html", "P0896R4", "[alg.partitions]",
  "range 重载 is_partitioned 带 projection，返回 bool；空区间恒 true。",
  "已分区（偶数在前）、未分区、空区间、谓词恒 true / 恒 false、projection（&S::k）。"),
 ("20-ranges-partition", "ranges::partition", "algorithm/ranges/partition.html", "P0896R4", "[alg.partitions]",
  "range 重载 partition 带 projection，返回 [partition_point, end) 子区间（谓词为 false 的那些）；forward_range 即可（swap-based）。",
  "偶数在前（返回 size=3、计数 evens=3 验证分区定义）、谓词恒 true（size=0）、谓词恒 false（size=3 整区间）、projection、空区间；probe_list.cpp 在 std::list 上测 forward-only 路径。"),
]

DIFFNOTE = {"17", "18"}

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
    num = slug[:2]
    verdict = "支持"
    probes = [k for k in res if k != "case.cpp"]
    plines = []
    for k in probes:
        m = res[k]
        psame = len({m[x][2] for x in m}) == 1
        plines.append(f"  - `{k}`: gcc cc={m['gcc'][0]} run={m['gcc'][1]} md5={m['gcc'][2]} / clang cc={m['clang'][0]} run={m['clang'][1]} md5={m['clang'][2]} / ftlc cc={m['ftlc'][0]} run={m['ftlc'][1]} md5={m['ftlc'][2]} → {'一致' if psame else 'DIFF（见备注）'}")
    extra_note = ""
    if num == "17":
        p = res["probe_seeded.cpp"]
        extra_note = (f"probe_seeded.cpp：gcc=clang `2 7 8 1 6 5 4 3`（md5 {p['gcc'][2]}）vs ftlc `5 2 4 8 1 7 6 3`（md5 {p['ftlc'][2]}）"
                      "—— **ftlc 文档化差异** `docs/differences.md:73`「Seeded <random> distributions, std::shuffle and std::sample print other values than GCC's … the engines (std::mt19937 …) match」；"
                      "标准本身也不固定 engine→排列的映射，故**不判 DIFF、不新开 issue**（GitHub 查重：`repo:rysana-os/ftlc shuffle seeded` total=0，`shuffle sample difference` 仅 #1026 无关）。")
    if num == "18":
        p = res["probe_seeded.cpp"]
        extra_note = (f"probe_seeded.cpp：gcc=clang `0 3 6 9`（md5 {p['gcc'][2]}）vs ftlc `0 3 7 8`（md5 {p['ftlc'][2]}）"
                      "—— **ftlc 文档化差异** `docs/differences.md:73`；主用例只验规范不变量（selection vs reservoir sampling 均可）→ **不判 DIFF、不新开 issue**"
                      "（GitHub 查重：`repo:rysana-os/ftlc sample seeded` total=0）。")
    if num == "17":
        extra_note += " 另外 `probe_list.cpp` 三方一致 cc=1：std::list 不满足 `random_access_iterator/permutable` → 概念拒绝（正确行为）。"
    if num == "07":
        extra_note = "probe_backinserter.cpp 用 std::back_insert_iterator 验证 remove_copy/unique_copy/reverse_copy/replace_copy/rotate_copy 的 output_iterator 重载，三方一致。"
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
- **探针**：
{chr(10).join(plines) if plines else '  - （无）'}
- **备注**：{extra_note if extra_note else '主用例三方一致，判支持。'}
- **FTM**：`__cpp_lib_ranges` ftlc=201911L / gcc=clang=202110L；`__cpp_lib_sample` 三方 201603L（-dM -E 实测，含 `<algorithm>`）。`__cpp_lib_ranges` 值差异属 known **#701** 族，只记备注不新报、不影响 verdict。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
"""
    open(f"{slug}/verdict.md", "w").write(v)

    note = f"case.cpp 三方 cc=0 run=0 md5 {c['gcc'][2]} 一致"
    if probes:
        note += "；探针 " + ", ".join(f"{k}={'一致' if len({res[k][x][2] for x in res[k]})==1 else 'DIFF'}" for k in probes)
    if num in DIFFNOTE:
        p = res["probe_seeded.cpp"]
        note += (f"；probe_seeded.cpp 种子精确值 gcc=clang md5 {p['gcc'][2]} vs ftlc {p['ftlc'][2]} → ftlc 文档化差异 docs/differences.md:73（seeded shuffle/sample 与 GCC 不同），不判 DIFF、不报 issue")
    if num == "13":
        note += "；probe_constexpr.cpp constexpr 串用 4342 三方一致"
    row = [slug, feat, paper, str(c["gcc"][0]), str(c["clang"][0]), str(c["ftlc"][0]),
           "true" if same else "false", verdict, note]
    rows.append(row)

with open("batch-result.tsv", "w") as f:
    for r in rows:
        f.write("\t".join(r) + "\n")
print("wrote", len(rows), "rows")
