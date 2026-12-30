#!/usr/bin/env python3
# Generates cmd.txt / verdict.md / batch-result.tsv from the sandbox records of gen-results.sh.
# usage: gen-verdicts.py <sandbox>
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
S = sys.argv[1]
ROOT = '/home/nick/workspace/01a2c5e9-cdc0-7297-9952-d106e638da16/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-15'

META = {
 '01-indirect_binary_predicate': ('std::indirect_binary_predicate', 'P0896R4', 'iterator/indirect_binary_predicate',
   '把「F 可以对两个解引用结果比较」抽象成 concept：F 对 I1/I2 的 4 种组合（indirect-value-t 与 iter_reference_t 的笛卡尔积）都满足 predicate。',
   'positive: ranges::less on int*; negative: void predicate; DIFF probe: Pure（只接受同为左值引用或同为纯右值）对 ByVal（iter_value_t<int>, iter_reference_t=int）= gcc/clang 0, ftlc 1'),
 '02-indirect_equivalence_relation': ('std::indirect_equivalence_relation', 'P0896R4', 'iterator/indirect_equivalence_relation',
   'equivalence_relation 的间接版本：F 在 I1/I2 的 4 种值/引用类型组合上都是等价关系，供 ranges 的比较类算法约束。',
   'positive: ranges::equal_to on int*; negative: void predicate; DIFF probe: Pure 对 ByVal = gcc/clang 0, ftlc 1'),
 '03-indirect_strict_weak_order': ('std::indirect_strict_weak_order', 'P0896R4', 'iterator/indirect_strict_weak_order',
   'strict_weak_order 的间接版本：F 在 I1/I2 的 4 种值/引用组合上都是严格弱序，sort/merge 等算法的约束来源。',
   'positive: ranges::less on int*/long*; negative: void predicate; DIFF probe: Pure 对 ByVal = gcc/clang 0, ftlc 1'),
 '04-indirectly_movable': ('std::indirectly_movable', 'P0896R4', 'iterator/indirectly_movable',
   'indirectly_readable 与 indirectly_writable 之间的关系：Out 能直接写入 iter_rvalue_reference_t<In>（直接移动）。',
   'positive: int*->int*; negative: int*->const int*; ByVal（prvalue *）->int* = 1'),
 '05-indirectly_movable_storable': ('std::indirectly_movable_storable', 'P0896R4', 'iterator/indirectly_movable_storable',
   '在 indirectly_movable 之上要求能经中间对象（iter_value_t<In> obj(iter_move(i))）完成移动。',
   'positive: int*->int*; negative: int*->const int*; NoMoveIt（value_type 不可移动）= 0'),
 '06-indirectly_copyable': ('std::indirectly_copyable', 'P0896R4', 'iterator/indirectly_copyable',
   'In 的 iter_reference_t 能直接写入 Out（直接拷贝）。',
   'positive: int*->int*；negative: int*->const int*；back_insert_iterator 为输出 = 1'),
 '07-indirectly_copyable_storable': ('std::indirectly_copyable_storable', 'P0896R4', 'iterator/indirectly_copyable_storable',
   '在 indirectly_copyable 之上要求经中间对象拷贝：Out 可写 iter_value_t<In> 的 4 种 cv/引用形式且 copyable。',
   'positive: int*->int*; negative: int*->const int*; NoCopyIt（value_type 不可拷贝）= 0'),
 '08-indirectly_swappable': ('std::indirectly_swappable', 'P0896R4', 'iterator/indirectly_swappable',
   '两个 indirectly_readable 类型的解引用结果可以互换：ranges::iter_swap(i1/i2) 四种组合均合法。',
   'int*=1, int*/const int*=0, int*/long*=1, NoSwapIt（无可交换值）=1（三方一致，iter_swap 走 move 交换）'),
 '09-indirectly_comparable': ('std::indirectly_comparable', 'P0896R4', 'iterator/indirectly_comparable',
   '跨两个范围的比较要求：把 Comp 作用在 projected<I1,Proj1> / projected<I2,Proj2> 上满足 indirect_binary_predicate。',
   'int*: less=1; S*+成员投影=1; void 比较器=0; ToLong 投影=1; int*/long*=1'),
 '10-permutable': ('std::permutable', 'P0896R4', 'iterator/permutable',
   'forward_iterator 加上「能重排」的要求：indirectly_movable_storable<I,I> && indirectly_swappable<I,I>。',
   'int*/list/flist=1; const int*=0; vector<MoveOnly>=1'),
 '11-mergeable': ('std::mergeable', 'P0896R4', 'iterator/mergeable',
   '归并算法的要求：两个 input_iterator 可拷贝进同一个 Out，且 Comp 对投影后的两者是严格弱序。',
   'int*/int*/int*=1; Out=const int*=0; 成员投影=1; void 比较器=0'),
 '12-sortable': ('std::sortable', 'P0896R4', 'iterator/sortable',
   '排序算法的要求：permutable<I> 且 Comp 对 projected<I,Proj> 满足 indirect_strict_weak_order。',
   'int*/list=1; S*（无 <）默认 less=0; S*+成员投影=1; const int*=0; void 比较器=0'),
 '13-indirect_result_t': ('std::indirect_result_t', 'P0896R4', 'iterator/indirect_result_t',
   '取得「用 F 调用各迭代器解引用结果」的结果类型：invoke_result_t<F, iter_reference_t<Is>...>，带 indirectly_readable/invocable 约束。',
   'cppreference 例子 5 例（const int*→long, move_iterator→int, const Fn+2→short, float*→int&, int**→void）+ identity/NoInv 探测'),
 '14-projected': ('std::projected', 'P0896R4', 'iterator/projected',
   '把 indirectly_readable 的 I 与 callable 的 Proj 组合成一个新的 indirectly_readable 类型（reference 为 Proj& 作用结果），并让 incrementable_traits 传播 difference_type；间接层防 ADL 误关联。',
   'P0=projected<int*,identity>、P1=projected<int*,Neg>、P2=projected<S*,int S::*> 的 value_type/iter_reference_t/difference_type 全一致；含 cppreference Holder<Incomplete>* ADL 例'),
 '15-default_sentinel_t': ('std::default_sentinel_t / std::default_sentinel', 'P0896R4', 'iterator/default_sentinel_t',
   '空类型标签 + 常量，用来表示「迭代器自己知道终点」的范围终点（如 counted_iterator）。',
   '类型为空、default_sentinel 常量类型正确、sentinel_for<default_sentinel_t, counted_iterator> 成立；运行期 sum=10 n=4'),
 '16-unreachable_sentinel_t': ('std::unreachable_sentinel_t / std::unreachable_sentinel', 'P0896R4', 'iterator/unreachable_sentinel_t',
   '空类型标签，表示无界区间的上界：与任何 weakly_incrementable 比较恒为 false，省掉每次循环比较。',
   'eq/eq2=0；constexpr strlen（ranges::find with unreachable_sentinel）=19 与 find_first("unsigned short int","short")=9 都在 static_assert 里成立'),
 '17-move_sentinel': ('std::move_sentinel', 'P0896R4', 'iterator/move_sentinel',
   'move_iterator 的哨兵适配器：包装任意 semiregular S，提供与 move_iterator 的 operator== 和 sized 的 operator-。',
   'sentinel_for/sized_sentinel_for/semiregular 均成立；运行期 n=4 dist=4 base 一致'),
 '18-common_iterator': ('std::common_iterator', 'P0896R4', 'iterator/common_iterator',
   '把 iterator/sentinel 不同的 non-common range 适配成 common_range，作为旧式（要求 common_range）函数的桥。',
   'input_or_output/forward_iterator/sentinel_for 均成立；运行期 sum=15 n=5 e-b=5'),
 '19-counted_iterator': ('std::counted_iterator', 'P0896R4', 'iterator/counted_iterator',
   '带「到终点距离」的迭代器适配器：count()/base()，与 default_sentinel 相等当且仅当 count==0。',
   'random_access_iterator 成立；count=4 dist=4 ci[2]=30；与 default_sentinel 遍历 sum=150 n=5'),
 '20-ranges-iter_move': ('std::ranges::iter_move', 'P0896R4', 'iterator/ranges/iter_move',
   '从迭代器取得右值引用（或 prvalue）的定制点对象：优先 ADL iter_move，否则 std::move(*t) / *t；被 ranges::iter_swap 与移动算法使用。',
   'int*/move_iterator/ProxIt（ADL iter_move）→ int&&；MoveOnly 搬走 v=1；NoDeref（ADL iter_move 但 * 返回 Tag&）仍可调用；int 不可调用'),
}

FTM = ('`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L'
       '（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）')

REPRO = r'''#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
// *i returns a prvalue int: iter_value_t<It> = int, iter_reference_t<It> = int
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
// callable on (int&,int&) and (int,int) only — NOT on the mixed (int&,int)/(int,int&)
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
int main(){
  std::printf("ibp=%d ier=%d isw=%d\n",
    (int)std::indirect_binary_predicate<Pure, ByVal, ByVal>,
    (int)std::indirect_equivalence_relation<Pure, ByVal, ByVal>,
    (int)std::indirect_strict_weak_order<Pure, ByVal, ByVal>);
  return 0;
}
'''

PROBE = r'''// sub-term probe for the DIFF: shows ftlc checks only iter_reference_t<A>,iter_reference_t<B>
// (int,int) and misses indirect-value-t<I> = iter_value_t<I>& combinations.
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
int main(){
  std::printf("pred_rr=%d pred_vv=%d pred_rv=%d pred_vr=%d\n",
    (int)std::predicate<Pure&, int&, int&>, (int)std::predicate<Pure&, int, int>,
    (int)std::predicate<Pure&, int&, int>, (int)std::predicate<Pure&, int, int&>);
  std::printf("val=%d ref=%d\n",
    (int)std::is_same_v<std::iter_value_t<ByVal>, int>,
    (int)std::is_same_v<std::iter_reference_t<ByVal>, int>);
  return 0;
}
'''

def parse(rec):
    out = {}
    for line in open(rec):
        p = line.rstrip('\n').split('\t')
        feat = p[0]; bn = p[1]
        out.setdefault(feat, {'feat': feat, 'cc': {}, 'run': {}, 'md5': {}, 'txt': {}})
        e = out[feat]
        e['cc'][bn] = (p[2], p[3], p[4])
        for x in p[5:]:
            t, kv = x.split(':', 1)
            if ',' in kv:
                r, m = kv.split(',')
                e['run'][t] = r.split('=')[1]; e['md5'][t] = m.split('=')[1]
            else:
                e['run'][t] = None
    for feat in out:
        for bn in out[feat]['cc']:
            for t in ('gcc', 'clang', 'ftlc'):
                p = os.path.join(S, 'run', feat, bn, t + '.out')
                if os.path.exists(p):
                    out[feat]['txt'][(bn, t)] = open(p, errors='ignore').read().strip()
    return out

data = parse(os.path.join(S, 'records.tsv'))
rows = []

def cmdtext(slug, name, paper):
    return f"""# {slug} — {name} ({paper}) · three-way compile/run, -std=c++20 -O0
# ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -nostdinc++ + -latomic)
S=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $S/home $S/tmp
export HOME=$S/home TMPDIR=$S/tmp LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
W={ROOT}/{slug}
C16=/mnt/sda1/gccdev/install/include/c++/16.2.0
for f in $W/*.cpp; do
  b=$(basename $f .cpp)
  FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -O0 $f -o $S/$b.ftlc; echo "ftlc_cc=$?"
  /mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O0 $f -o $S/$b.gcc -pthread; echo "gcc_cc=$?"
  /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 -std=c++20 -O0 \\
    -nostdinc++ -isystem $C16 -isystem $C16/x86_64-pc-linux-gnu -isystem $C16/backward \\
    $f -o $S/$b.clang -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -latomic; echo "clang_cc=$?"
  for t in ftlc gcc clang; do $S/$b.$t > $S/$b.$t.out; echo "$t run_rc=$? md5=$(md5sum < $S/$b.$t.out | cut -d' ' -f1)"; done
done
# batch runner: bash gen-results.sh <sandbox>  → 每目录 result.txt + <sandbox>/records.tsv
# FTM: FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -dM -E -x c++ /dev/null | grep -E '__cpp_lib_(concepts|ranges) '
"""

for slug in sorted(data):
    e = data[slug]; name, paper, page, why, usecase = META[slug]
    d = os.path.join(HERE, slug)
    # cmd.txt
    open(os.path.join(d, 'cmd.txt'), 'w').write(cmdtext(slug, name, paper))
    gcc_cc, clang_cc, ftlc_cc = e['cc']['case']
    md5s = {t: e['md5'].get(t) for t in ('gcc', 'clang', 'ftlc')}
    runs = {t: e['run'].get(t) for t in ('gcc', 'clang', 'ftlc')}
    same = (len(set(md5s.values())) == 1 and None not in md5s.values()
            and all(r == '0' for r in runs.values())
            and gcc_cc == clang_cc == ftlc_cc == '0')
    verdict = '支持' if same else 'DIFF'
    gcc_out = e['txt'].get(('case', 'gcc'), '').replace('\n', '|')
    ftlc_out = e['txt'].get(('case', 'ftlc'), '').replace('\n', '|')
    clang_out = e['txt'].get(('case', 'clang'), '').replace('\n', '|')
    os.makedirs(d, exist_ok=True)
    # repro/gcc/clang/ftlc md5 from repro_min.cpp if present
    extra = ''
    if verdict == 'DIFF':
        v = f"""# {slug} — {name}

**判定：DIFF**

- **feature**：{name} · **paper**：{paper} · **cxx std**：C++20 · **page**：{page}
- **规范**：cppreference 本地 `cppreference cpp/iterator/{os.path.basename(page)}.html`；ISO [iterator.concept.indirectcallable]（`indirect_binary_predicate` / `indirect_equivalence_relation` / `indirect_strict_weak_order` 要求 F 对 I1、I2 的 **4 种组合**（indirect-value-t↔iter_reference_t 的笛卡尔积）都满足 predicate/relation；C++20 原文写 `iter_value_t<I>&`，P2609R3 改为 `indirect-value-t<I>`）。
- **为什么引入**：{why}
- **用例**：`case.cpp` — {usecase}
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc/clang out `{gcc_out}|` md5 {md5s['gcc']}；ftlc out `{ftlc_out}|` md5 {md5s['ftlc']}；run_same=false。
- **FTM**：{FTM}
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 {S}
- **DIFF 详情**：`repro_min.cpp` 最小复现（`Pure` 谓词只接受「同为左值引用或同为纯右值」两个实参 + 解引用返回 prvalue 的迭代器 `ByVal`）：gcc/clang 判 `{name}<Pure, ByVal, ByVal>` = **0**，ftlc 判 **1**（过于宽松）。ftlc 源码 `src/rt/prelude/type_traits.hpp:1066`（`indirect_binary_predicate`）/ `ranges.hpp:127-131`（`indirect_equivalence_relation`、`indirect_strict_weak_order`）只写了 `predicate<F&, iter_reference_t<A>, iter_reference_t<B>>` 一个组合，缺 `indirect-value-t` 与 `iter_reference_t` 的另外 3 个组合（`type_traits.hpp:1068` 的 `indirectly_comparable` 走同一路径）。查重见 `dedup-search.txt`、`issue-draft.md`（HP 复核后再提，与新 issue 候选 01 同根因，合并一条）。
"""
        open(os.path.join(d, 'repro_min.cpp'), 'w').write(REPRO)
        open(os.path.join(d, 'probe_ftlc_source_terms.cpp'), 'w').write(PROBE)
    else:
        v = f"""# {slug} — {name}

**判定：支持**

- **feature**：{name} · **paper**：{paper} · **cxx std**：C++20 · **page**：{page}
- **规范**：cppreference 本地 `cppreference cpp/iterator/{os.path.basename(page)}.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：{why}
- **用例**：`case.cpp` — {usecase}
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc={gcc_cc} clang_cc={clang_cc} ftlc_cc={ftlc_cc}；三方 run_rc=0，stdout md5 {md5s['gcc']}，输出 `{gcc_out}|`。
- **FTM**：{FTM}
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 {S}
"""
    open(os.path.join(d, 'verdict.md'), 'w').write(v)
    note = ('DIFF (same root cause as 01: indirect_* concepts check only iter_reference_t combo)'
            if verdict == 'DIFF' else usecase[:150])
    rows.append('\t'.join([slug, name, paper, gcc_cc, clang_cc, ftlc_cc,
                           'true' if same else 'false', verdict, note]))

open(os.path.join(HERE, 'batch-result.tsv'), 'w').write('\n'.join(rows) + '\n')
print('wrote', len(rows), 'rows')
