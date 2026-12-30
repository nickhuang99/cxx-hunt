import os, re

ENV = "ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic"
CMD = """# {d} — three-way compile/run, -std=c++20 -O0
# ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers + -latomic)
S=$(mktemp -d /tmp/ftlc-worker-XXXXXX); mkdir -p $S/home $S/tmp; export HOME=$S/home TMPDIR=$S/tmp LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
W=$(pwd)/{d}
C16=/mnt/sda1/gccdev/install/include/c++/16.2.0

# --- case.cpp
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -O0 $W/case.cpp -o $S/ftlc.out; echo ftlc_cc=$?
/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O0 $W/case.cpp -o $S/gcc.out -pthread; echo gcc_cc=$?
/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 -std=c++20 -O0 \\
  -nostdinc++ -isystem $C16 -isystem $C16/x86_64-pc-linux-gnu -isystem $C16/backward \\
  $W/case.cpp -o $S/clang.out -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -latomic; echo clang_cc=$?
$S/ftlc.out; echo ftlc_run=$?; $S/gcc.out; echo gcc_run=$?; $S/clang.out; echo clang_run=$?

# batch runner: bash gen-results.sh <sandbox> regenerates result.txt for all 20 dirs
# FTM: FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -dM -E -x c++ /dev/null | grep -E '__cpp_lib_(concepts|ranges)'
"""
CMD_EXTRA = {
 '06-sentinel_for': """
# --- probe_neg_veciter_is_ptr.cpp / repro_min.cpp (DIFF probes: vector::iterator is a raw pointer in ftlc)
""",
}

dirs = sorted([d for d in os.listdir('.') if re.match(r'^\d\d-', d)])
assert len(dirs)==20, len(dirs)

# per-dir metadata: (verdict, feature, paper, page, summary, spec, why, cases_text, ftm)
META = {
'01-indirectly_readable': ('支持','std::indirectly_readable','P0896R4','iterator/indirectly_readable',
  'int*/vector(iter,const_iter)/list/string 读迭代器均 true，非解引用类型 false，ReadProxy(值返回*) true',
  'cppreference local cpp/iterator/indirectly_readable.html；ISO [iterator.concept.readable]',
  '把「迭代器能读出什么」抽象成一个 concept：*i 可转成 common_reference_with value_type&& 的值类型，供 ranges:: 算法约束。',
  'positive: int*, vector<int>::iterator, const_iterator, list, string; negative: NotDeref (no operator*), ReadProxy (proxy by value)'),
'02-indirectly_writable': ('支持','std::indirectly_writable','P0896R4','iterator/indirectly_writable',
  'int* writable with int=true，const char*/void=false；back_insert_iterator/ostream_iterator 均 true',
  'cppreference cpp/iterator/indirectly_writable.html；ISO [iterator.concept.writable]',
  '约束算法能往 *o 里写值（含代理写入：back_insert_iterator / ostream_iterator），是 output_iterator 与 ranges::fill/copy 的基础。',
  'positive: int*<-int, back_insert_iterator<-int, ostream_iterator<-int; negative: int*<-const char*, int*<-void'),
'03-weakly_incrementable': ('支持','std::weakly_incrementable','P0896R4','iterator/weakly_incrementable',
  'int*, 自定义 Inc=true；BadDiff(unsigned difference_type)=false；NoInc=false；bool=false',
  'cppreference cpp/iterator/weakly_incrementable.html；ISO [iterator.concept.winc]',
  '只有 ++（前置/后置）和 difference_type 的最小可递增要求，是 input_or_output_iterator 的底座。',
  'positive: int*, Inc, BadDiff=0 (unsigned is not signed-integer-like), NoInc=0, bool=0'),
'04-incrementable': ('支持','std::incrementable','P0896R4','iterator/incrementable',
  'int*/WithEq/vector iter=true；NoEq(无 operator==)=false',
  'cppreference cpp/iterator/incrementable.html；ISO [iterator.concept.winc]',
  '在 weakly_incrementable 上加入 regular（equality_comparable）：可多次遍历的迭代器（forward 及以上）的最小要求。',
  'positive: int*, WithEq, vector::iterator; negative: NoEq (not equality_comparable)'),
'05-is-integer-like': ('支持','is-integer-like / is-signed-integer-like (exposition-only)','P0896R4','iterator/is-integer-like',
  '通过 weakly_incrementable<IncT<D>> 观测：signed int/long long/short/ptrdiff=true；unsigned/bool/float=false',
  'cppreference cpp/iterator/is-integer-like.html；ISO [iterator.concept.winc]（__is_integer_like / __is_signed_integer_like 为 exposition-only）',
  '区分「整数型」与「可作 difference_type 的整数型」：weakly_incrementable 要求 iter_difference_t 是 signed-integer-like，bool 被显式排除。',
  'observed via weakly_incrementable<IncT<D>>: int=1, unsigned=0, bool=0, long long=1, short=1, ptrdiff_t=1, float=0'),
'06-sentinel_for': ('DIFF','std::sentinel_for','P0896R4','iterator/sentinel_for',
  'DIFF: ptr/ptr, long/ptr, BadSnt, ptr/Snt 三方一致（1 0 0 1）；但 viter_snt — sentinel_for<Snt, vector<int>::iterator> — gcc/clang=0，ftlc=1（ftlc 把 vector::iterator 当成 int* 原始指针）',
  'cppreference cpp/iterator/sentinel_for.html；ISO [iterator.concept.sentinel]（semiregular<S> && input_or_output_iterator<I> && weakly-equality-comparable-with<S,I>）',
  '把「结束位置」与「迭代器类型」解耦：一个 sentinel 可以不是迭代器，只要与迭代器 weakly-equality-comparable 即可。',
  'positive: int*/int*, Snt/int*, BadSnt/int*=0, long/int*=0; DIFF: Snt/vector<int>::iterator gcc=0 ftlc=1'),
'07-sized_sentinel_for': ('支持','std::sized_sentinel_for','P0896R4','iterator/sized_sentinel_for',
  'ptr/ptr=1、SntSub(有 operator-)=1、SntNoSub(无)=0、long/ptr=0；运行期 dist=0，三方同输出',
  'cppreference cpp/iterator/sized_sentinel_for.html；ISO [iterator.concept.sizedsentinel]',
  'sentinel 与迭代器之差可用 O(1) 求出（distance(ranges::begin(r), ranges::end(r))），ranges::sized_range 的基础。',
  'positive: int*/int*, SntSub/int*; negative: SntNoSub/int* (no operator-), long/int*'),
'08-input_iterator': ('支持','std::input_iterator','P0896R4','iterator/input_iterator',
  'int*/vector iter/InIter/istream_iterator=true；OutOnly(output_iterator_tag)=false；back_insert_iterator=false',
  'cppreference cpp/iterator/input_iterator.html；ISO [iterator.concept.input]',
  '单遍读迭代：input_or_output_iterator + indirectly_readable + 派生自 input_iterator_tag。',
  'positive: int*, vector iter, InIter, istream_iterator; negative: OutOnly, back_insert_iterator'),
'09-output_iterator': ('支持','std::output_iterator','P0896R4','iterator/output_iterator',
  'int*<-int=true，int*<-const char*=false；back_insert_iterator/ostream_iterator<-int=true；back_insert_iterator<-const char*=false',
  'cppreference cpp/iterator/output_iterator.html；ISO [iterator.concept.output]',
  '约束只写迭代器与其可写值类型（indirectly_writable），配合弱递增可用于 ranges::fill/copy 输出端。',
  'positive: int*<-int, back_insert_iterator<-int, ostream_iterator<-int, vector iter<-int; negative: ptr<-const char*, backins<-const char*'),
'10-input_or_output_iterator': ('支持','std::input_or_output_iterator','P0896R4','iterator/input_or_output_iterator',
  'int*/It/vector iter/back_insert_iterator=true；Bare=false；OnlyDeref(无++)=false；IncNoDeref(*会 void)=true',
  'cppreference cpp/iterator/input_or_output_iterator.html；ISO [iterator.concept.iterator]',
  '最弱迭代器概念：可递增且可解引用（*i 产生一个可引用的类型）—— range 的「强迭代器」底线。',
  'positive: int*, It, vector iter, back_insert_iterator; negative: Bare, OnlyDeref'),
'11-forward_iterator': ('支持','std::forward_iterator','P0896R4','iterator/forward_iterator',
  'int*/vector/list/forward_list iter=true；istream_iterator=false；back_insert_iterator=false',
  'cppreference cpp/iterator/forward_iterator.html；ISO [iterator.concept.forward]',
  '多遍保证：incrementable + input_iterator + sentinel_for<I,I> + 派生自 forward_iterator_tag（要求可比较、可默认构造）。',
  'positive: int*, vector/list/forward_list iter; negative: istream_iterator, back_insert_iterator'),
'12-bidirectional_iterator': ('支持','std::bidirectional_iterator','P0896R4','iterator/bidirectional_iterator',
  'int*/vector/list iter=true；forward_list iter=false',
  'cppreference cpp/iterator/bidirectional_iterator.html；ISO [iterator.concept.bidir]',
  '可在 forward_iterator 上 -- 后退，派生自 bidirectional_iterator_tag。',
  'positive: int*, vector/list iter; negative: forward_list iter'),
'13-random_access_iterator': ('支持','std::random_access_iterator','P0896R4','iterator/random_access_iterator',
  'int*/vector iter=true；list/forward_list iter=false；运行期 lt=1 ge=1 v=30 d=2',
  'cppreference cpp/iterator/random_access_iterator.html；ISO [iterator.concept.random.access]',
  '随机访问：+ - ++ -- += -= [] 以及全序与 sized_sentinel_for，派生自 random_access_iterator_tag。',
  'positive: int*, vector iter; negative: list iter, forward_list iter; runtime: *(it+2)=30, (it+2)-it=2'),
'14-contiguous_iterator': ('支持','std::contiguous_iterator','P0896R4','iterator/contiguous_iterator',
  'int*/vector iter/const_iter=true；list/forward_list=false；to_address(it)==v.data()，to_address(it+2)-to_address(it)=2',
  'cppreference cpp/iterator/contiguous_iterator.html；ISO [iterator.concept.contiguous]',
  '保证元素在内存中连续：random_access_iterator + 派生自 contiguous_iterator_tag + to_address 语义；让 ranges 算法可用 memmove 等。',
  'positive: int*, vector iter/const_iter, sameptr=1, d=2; negative: list, forward_list'),
'15-iterator-tags': ('支持','input_iterator_tag / output_iterator_tag / forward_iterator_tag / bidirectional_iterator_tag / random_access_iterator_tag / contiguous_iterator_tag','P0896R4','iterator/iterator_tags',
  'contiguous_iterator_tag 继承链 contiguous->random_access->bidirectional->forward->input 全部 true，contiguous->output false；output 与 input 互不继承；iterator_traits<int*>::iterator_category == random_access_iterator_tag',
  'cppreference cpp/iterator/iterator_tags.html；ISO [iterator.tags]',
  'C++20 新增 contiguous_iterator_tag（继承自 random_access_iterator_tag）；迭代器标签的 is_base_of 继承链是 ranges 算法分派的依据。',
  'is_base_of checks on tag hierarchy; static_assert on contiguous -> random_access chain'),
'16-iter-t-aliases': ('支持','iter_value_t / iter_difference_t / iter_reference_t / iter_const_reference_t / iter_rvalue_reference_t / iter_common_reference_t','P0896R4 + P2259R1 (DR, iter_rvalue_reference_t / iter_common_reference_t)','iterator/iter_t',
  'iter_value_t<int*>=int, iter_difference_t=ptrdiff_t, iter_reference_t=int&, iter_rvalue_reference_t=int&&, iter_common_reference_t=int&, iter_value_t<const int* const>=int 全 true',
  'cppreference cpp/iterator/iter_t.html；ISO [iterator.assoc.types]',
  '把「迭代器的关联类型」从迭代器类抽成别名模板，供 ranges 算法与 projection 使用（C++20 引入，P2259R1 修正了 iter_rvalue_reference_t/iter_common_reference_t）。',
  'is_same_v checks for the six aliases on int* and const int* const'),
'17-incrementable-traits': ('支持','std::incrementable_traits','P0896R4','iterator/incrementable_traits',
  'int*/const int* -> ptrdiff_t；WithDiff -> int；WithSub(long op-) -> long；WithSubDbl(double op-) 无 difference_type（非 integral 约束）；Empty 无；const WithDiff -> int',
  'cppreference cpp/iterator/incrementable_traits.html；ISO [iterator.incrementable.traits]',
  '在 iterator_traits 之外给「非标准迭代器/指针」可定制的 difference_type 计算（含 operator- 回退）。',
  'ptrdiff_t for pointers; difference_type member; operator- integral fallback; empty primary for no match; const T forwards'),
'18-indirectly-readable-traits': ('支持','std::indirectly_readable_traits','P0896R4','iterator/indirectly_readable_traits',
  'int*/const int*/int[3]/const int[3]/WithValue/WithElem 均得 value_type；WithBoth(value_type 与 element_type 冲突) 无 value_type；const WithValue -> int',
  'cppreference cpp/iterator/indirectly_readable_traits.html；ISO [iterator.traits]',
  '给「可读类型」（指针、数组、带 value_type/element_type 的代理）计算 value_type；两者冲突时为空。',
  'ptr/array/value_type/element_type/conflict->empty/const forward'),
'19-indirectly-unary-invocable': ('支持','std::indirectly_unary_invocable / std::indirectly_regular_unary_invocable','P0896R4 + P2609R3 (DR, indirect-value-t) + P2997R1 (DR)','iterator/indirectly_unary_invocable',
  'fn/lam/reg_lam=true；ValRefDiff(invoke_result int vs long 不 common_reference)=false；NonInv=false；res=6',
  'cppreference cpp/iterator/indirectly_unary_invocable.html；ISO [iterator.concept.indirectunaryinvocable]',
  '一元可调用对象作用在「迭代器所引用的类型」上：要求 F& 对 indirect-value-t<I> 与 iter_reference_t<I> 均可调用，且两结果 common_reference_with；regular 版再要求 regular_invocable。',
  'positive: &square, lambda; negative: ValRefDiff (int vs long), NonInv; reg_lam=1'),
'20-indirect-unary-predicate': ('支持','std::indirect_unary_predicate','P0896R4 + P2609R3 (DR, indirect-value-t) + P2997R1 (DR)','iterator/indirect_unary_predicate',
  'IsEven<vector iter>=1, IsEven<int*>=1, ReturnsInt(int, 是 boolean-testable)=1, ReturnsVoid=0, ExplicitBool=0, NonCopyable=0, std::less<int>(不可调用 int)=0',
  'cppreference cpp/iterator/indirect_unary_predicate.html；ISO [iterator.concept.indirectunarypredicate]',
  '算法的一元谓词参数：F& 对 indirect-value-t<I> 与 iter_reference_t<I> 都要满足 predicate（返回 boolean-testable 且 copy_constructible<F>）。',
  'positive: IsEven (vector iter + int*), ReturnsInt; negative: ReturnsVoid, ExplicitBool, NonCopyable(非 copy_constructible), std::less<int>'),
}

# run facts: use the result.txt produced by gen-results.sh
def read_result(d):
    t = open(os.path.join(d,'result.txt')).read()
    cc = re.search(r'^-- case : gcc_cc=(\d) clang_cc=(\d) ftlc_cc=(\d)', t, re.M)
    g = re.search(r'gcc run_rc=(\d+) md5=([0-9a-f]+) out=(.*)', t)
    c = re.search(r'clang run_rc=(\d+) md5=([0-9a-f]+) out=(.*)', t)
    f = re.search(r'ftlc run_rc=(\d+) md5=([0-9a-f]+) out=(.*)', t)
    return cc, g, c, f

FTM = {
}
for _d in dirs:
    FTM[_d] = "`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）"

rows = []
for i, d in enumerate(dirs, 1):
    verdict, feature, paper, page, summ, spec, why, cases = META[d]
    cc, g, c, f = read_result(d)
    gcc_cc, clang_cc, ftlc_cc = cc.group(1), cc.group(2), cc.group(3)
    same = 'true' if (g and c and f and g.group(2)==c.group(2)==f.group(2)) else 'false'
    # cmd.txt
    open(os.path.join(d,'cmd.txt'),'w').write(CMD.format(d=d) + CMD_EXTRA.get(d,''))
    # verdict.md
    o_g = g.group(3) if g else '-'
    o_f = f.group(3) if f else '-'
    lines = []
    lines.append(f"# {d} — {feature}")
    lines.append("")
    lines.append(f"**判定：{verdict}**")
    lines.append("")
    lines.append(f"- **feature**：{feature} · **paper**：{paper} · **cxx std**：C++20 · **page**：{page}")
    lines.append(f"- **规范**：cppreference 本地 `{spec}`")
    lines.append(f"- **为什么引入**：{why}")
    lines.append(f"- **用例**：`case.cpp` — {cases}")
    lines.append(f"- **实测**：gcc_cc={gcc_cc} clang_cc={clang_cc} ftlc_cc={ftlc_cc}；"
                 + (f"gcc out `{o_g}` md5 {g.group(2)}；ftlc out `{o_f}` md5 {f.group(2)}" if g and f else
                    f"三方 cc 非 0（同拒）：gcc/clang/ftlc 首行 error 见 result.txt"))
    lines.append(f"- **三方同输出**：{same}")
    lines.append(f"- **FTM**：{FTM.get(d, '')}")
    lines.append(f"- **环境**：{ENV} ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）")
    if d == '06-sentinel_for':
        lines.append("- **DIFF 详情**：`repro_min.cpp` / `probe_neg_veciter_is_ptr.cpp` — ftlc 把 `std::vector<int>::iterator` 与 `int*` 视为同一类型"
                     "（`is_same_v<VI,int*>=1`，`iterator_traits<>` 与 int* 相同），于是 `sentinel_for<Snt, vector<int>::iterator>` 在 ftlc=1，"
                     "而 gcc/clang（`__gnu_cxx::__normal_iterator`）判 0。见 `issue-draft.md` / `dedup-search.txt`（查重 0 命中 → 新 issue 候选，HP 复核后再提）。")
    open(os.path.join(d,'verdict.md'),'w').write('\n'.join(lines)+'\n')
    note = summ
    rows.append('\t'.join([d, feature, paper, gcc_cc, clang_cc, ftlc_cc, same, verdict, note]))

open('batch-result.tsv','w').write('\n'.join(rows)+'\n')
print('wrote', len(rows), 'rows; cols', set(r.count('\t')+1 for r in rows))
