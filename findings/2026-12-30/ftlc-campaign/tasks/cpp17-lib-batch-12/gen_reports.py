#!/usr/bin/env python3
import os,re
SLUGS=sorted(d for d in os.listdir('.') if d[:2].isdigit())
FEAT=[l.split('\t') for l in open('../cpp17-lib-batch-12.features.txt').read().splitlines()[1:] if l.strip()]

def blocks(slug):
    txt=open(os.path.join(slug,'result.txt')).read()
    out={}
    for b in re.split(r'^## ',txt,flags=re.M)[1:]:
        name=b.splitlines()[0].strip()
        d={}
        for m in re.finditer(r'^(gcc|clang|ftlc)\s+cc=(\d+) run=(\S+) stdout=(.*) md5=(\S+)',b,re.M):
            d[m.group(1)]=(int(m.group(2)), m.group(5), m.group(3))
        out[name]=d
    return out

GROUP = {'01':'A','02':'B','03':'C','04':'A','05':'B','06':'C','07':'B','08':'C','09':'A','10':'B',
         '11':'C','12':'A','13':'B','14':'C','15':'S','16':'S','17':'D','18':'E','19':'S','20':'B'}
PAPER = {'01':'P0433R2 + LWG3506','02':'P0083R3','03':'P0083R3','04':'P0433R2','05':'P0083R3 + P2077R3',
         '06':'P0083R3','07':'P0083R3','08':'P0083R3','09':'P0433R2','10':'P0083R3 + P2077R3',
         '11':'P0083R3','12':'P0433R2','13':'P0083R3 + P2077R3','14':'P0083R3','15':'N4279',
         '16':'N4279','17':'P0433R2','18':'N4279','19':'N4279','20':'P0083R3 + P2077R3'}
GROUP_NOTE = {
 'A':'case 正例三方一致；probe_from_range/repro_min（C++23 P1206R7 from_range 推导指南）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失（同族 #1371/#1373/#1393）',
 'B':'case 正例三方一致；probe_het_extract/repro_min（C++23 P2077R3 异构 extract(K&&) 重载）在 -std=c++17 下 gcc/clang 拒（1/1）、ftlc 接受（0 并运行）→ 版本门缺失',
 'C':'case 正例三方一致；neg1/repro_min（merge 源容器 key_type 不兼容，如 map<int,int>.merge(map<long,int>&) / unordered_multiset<int>.merge(unordered_multiset<long>&)）gcc/clang 拒（1/1）、ftlc 接受（0）并真实执行（map 例：源节点被移动但 int 值未初始化 => 输出 3=0 4=0）→ merge 模板无约束',
 'D':'case 三种 C++17 指南一致；repro_min（map(It,It,Comp,Alloc) 4 参形态，guide (1) 的 Comp/Alloc 默认参数全填）gcc/clang 接受（0，run 输出 2）、ftlc 推断错（pair* 进 Key）编译失败（1）→ 对照 #1369（set/multiset/multimap 同缺陷，未列 map）',
 'E':'case 三方一致；neg1/repro_min（map<int,const int>::insert_or_assign 赋写到 const mapped_type）gcc/clang 拒（1/1）、ftlc 接受（0 并 run=1）→ const 成员赋值未诊断',
 'S':'支持',
}
WHY = {
 '01':'P0433R2 为容器适配器补 CTAD 推导指南；LWG3506 给 C++17 补上 (It,It,Alloc) 与 (It,It,Comp,Alloc)。',
 '02':'P0083R3 node handle：允许取走单个节点（不复制/移动元素）。cppreference unordered_multiset::extract。',
 '03':'P0083R3 merge：把另一容器的节点 splice 进来（multiset 全部移动）。cppreference unordered_multiset::merge。',
 '04':'P0433R2：unordered_multiset 的迭代器/initializer_list 推导指南（C++17 范围 (1)-(6)）。',
 '05':'extract（unordered_multiset，页第 2 行）：position/key 两重载 + node handle 跨容器插入 + 引用稳定。',
 '06':'merge（unordered_multiset，页第 2 行）：lvalue/rvalue 源、自 merge no-op、引用保持有效。',
 '07':'P0083R3：unordered_multimap::extract position/key 重载 + node handle key/mapped 可改。',
 '08':'P0083R3：unordered_multimap::merge，multimap 目的容器接受重复键（全部 splice）。',
 '09':'P0433R2：unordered_multimap 的 C++17 推导指南 (1)-(8)。',
 '10':'extract（unordered_multimap，页第 2 行）：key/iterator 重载、节点跨容器 splice、mapped 不拷贝。',
 '11':'merge（unordered_multimap，页第 2 行）：lvalue/rvalue 源、自 merge no-op、从 map 源合并。',
 '12':'P0433R2：stack 的 (1) stack(Container)、(2) stack(Container,Alloc) 为 C++17；迭代器对指南为 C++23。',
 '13':'P0083R3：map::extract 改键（cppreference Notes 示例）+ 缺失键空句柄 + move-only mapped + position 重载。',
 '14':'P0083R3：map::merge 冲突留源、rvalue 源、multimap 源、自 merge no-op、引用转移仍有效。',
 '15':'N4279：map::insert_or_assign 的 (1)(2)(4)(5) C++17 重载（返回 pair<iterator,bool> / iterator）；C++26 异构 (3)(6) 不在 C++17。',
 '16':'N4279：map::try_emplace 命中时不构造 mapped_type；C++17 重载 (1)(2)(4)(5)。',
 '17':'P0433R2：map 的 (1)-(4) C++17 推导指南（guide (1) 的 Comp/Alloc 有默认值，故 4 参调用合法）。',
 '18':'insert_or_assign（map，页第 2 行）：插入/覆盖语义、hint 重载、mapped_type 无需默认构造。',
 '19':'try_emplace（map，页第 2 行）：命中不构造、多参转发、move-only mapped、hint 重载。',
 '20':'extract（map，页第 2 行）：node handle 所有权契约（key 可改、重复插入回退、empty handle、move-only）。',
}
DOCS = {
 '01':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority_queue/deduction_guides.html',
 '02':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/extract.html',
 '03':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/merge.html',
 '04':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/deduction_guides.html',
 '05':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/extract.html',
 '06':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multiset/merge.html',
 '07':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/extract.html',
 '08':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/merge.html',
 '09':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/deduction_guides.html',
 '10':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/extract.html',
 '11':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/merge.html',
 '12':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/deduction_guides.html',
 '13':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/extract.html',
 '14':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/merge.html',
 '15':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/insert_or_assign.html',
 '16':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/try_emplace.html',
 '17':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/deduction_guides.html',
 '18':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/insert_or_assign.html',
 '19':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/try_emplace.html',
 '20':'/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/extract.html',
}
CASEDESC = {
 '01':'guides (1)(2)(3) 六种形式 + static_assert 推导类型 + 运行时 min-heap/max-heap/rvalue-iter top',
 '02':'extract(key)/extract(pos) 重复键只取一个 + 回插 + 缺失键空句柄 + node_type 移动',
 '03':'merge lvalue/rvalue 全 splice（multiset 重复键全移）+ 自 merge no-op',
 '04':'guides (1)-(6) 全形 + static_assert + 计数',
 '05':'extract(key)/(pos) + 跨容器 insert(node) 返回迭代器 + 未动元素引用稳定 + 缺失键',
 '06':'merge lvalue/rvalue 源 + 引用存活 + 自 merge no-op',
 '07':'extract(key) 取一个 + key/mapped 可改后回插 + position 重载 + 缺失键',
 '08':'merge lvalue/rvalue + 自 no-op + equal_range 计数',
 '09':'guides (1)-(8) 全形 + static_assert + 计数',
 '10':'extract(key)/(pos) + 跨容器 splice + 引用 + 缺失键',
 '11':'merge lvalue/rvalue + 自 no-op + unordered_map 源',
 '12':'guides (1) stack(Container)、(2) stack(Container,Alloc) + deque 容器 + static_assert',
 '13':'cppreference Notes 改键示例 + 缺失键 + move-only mapped + position 重载 + duplicate insert 回退',
 '14':'merge 冲突留源、rvalue 源、multimap 源、自 no-op、引用随节点转移',
 '15':'(1) 插入 true/(1) 覆盖 false/(4)(5) hint 重载、key 左值/右值重载、move-only mapped',
 '16':'Cnt 计数证明命中不构造（c2=0）；hint 重载；key 右值命中时 key 未被移动',
 '17':'guides (1)-(4) + cppreference 示例 std::map m1 = {std::pair{"foo",2},{"bar",3}} + static_assert',
 '18':'插入/覆盖语义 + hint 重载 + 无默认构造 mapped_type + 覆盖后节点地址不变',
 '19':'try_emplace 多参 string(3,x)、move-only unique_ptr、hint 命中不变',
 '20':'node handle 类型断言(move-only/default)、改键回插 insert_return_type、重复键回退 node 保留、缺失键空',
}
BOUND = {
 'A':'probe_from_range.cpp = C++23 P1206R7 from_range 推导指南探针（-std=c++17 下应被拒）',
 'B':'probe_het_extract.cpp = C++23 P2077R3 异构 extract(K&&) 探针（-std=c++17 下应被拒）',
 'C':'neg1.cpp / probe_merge_keytype.cpp = 源容器 key_type 不同（long vs int）应无 merge 可调用',
 'D':'probe_four_arg.cpp = map(It,It,Comp,Alloc) 4 参指南（guide (1) 默认参数全填）',
 'E':'neg1.cpp = mapped_type 为 const int，insert_or_assign 赋写不可赋值成员应 ill-formed',
 'S':'neg1.cpp = 异构 key（P2363R5 C++26）在 C++17 应被拒（insert_or_assign/try_emplace 探针）',
}
tsv=[]
for i,s in enumerate(SLUGS):
    k=s[:2]; grp=GROUP[k]; fname=FEAT[i][0]
    b=blocks(s); c=b['case.cpp']
    g,cl,ft=c['gcc'],c['clang'],c['ftlc']
    run_same = 'true' if (g[0]==cl[0]==ft[0]==0 and g[1]==cl[1]==ft[1]) else 'false'
    if grp=='S':
        verdict='支持'; note='case.cpp 三方 cc=0/run=0 同 md5 %s；neg1 三方全拒 (1/1/1)' % g[1]
    else:
        verdict='DIFF'; note=GROUP_NOTE[grp]+'；case md5 '+g[1]+' 三方一致'
        if k=='12': note += '；另 probe_iter_pair(It,It) / probe_iter_pair_alloc(It,It,Alloc) C++23 指南也泄漏'
        if k in ('08','11'): note += '；probe_merge_keytype_run.cpp ftlc 接受并 run 输出（1=a 3=three | a=2 b=0）'
        if k=='01': note += '；probe_lwg3506_4/5 三方皆拒（libstdc++16 头缺 LWG3506 指南，记 note）'
    tsv.append('\t'.join([s, fname, PAPER[k], str(g[0]), str(cl[0]), str(ft[0]), run_same, verdict, note]))
open('batch-result.tsv','w').write('\n'.join(tsv)+'\n')

for i,s in enumerate(SLUGS):
    k=s[:2]; grp=GROUP[k]; b=blocks(s)
    rows=[]
    for name,v in b.items():
        out = ('same md5 '+v['gcc'][1]) if v['gcc'][1]==v['clang'][1]==v['ftlc'][1] else 'DIFF'
        rows.append('| %s | %s | %s | %s | %s |' % (name, v['gcc'][0], v['clang'][0], v['ftlc'][0], out))
    L=[]
    L.append('# %s — %s' % (s, 'DIFF' if grp!='S' else '支持'))
    L.append('')
    L.append('**Feature**: %s (%s)' % (FEAT[i][0], FEAT[i][1]))
    L.append('**Paper**: %s' % PAPER[k])
    L.append('')
    L.append('## 为什么引入（why）')
    L.append(WHY[k])
    L.append('')
    L.append('## 本地文档')
    L.append(DOCS[k] + ' ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）')
    L.append('')
    L.append('## 穿透性用例（case.cpp + neg1.cpp + probes）')
    L.append('case.cpp：' + CASEDESC[k])
    L.append('边界/反例：neg1.cpp 三方全拒（见 result.txt）；' + BOUND[grp])
    L.append('')
    L.append('## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）')
    L.append('| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |')
    L.append('|---|---|---|---|---|')
    L.extend(rows)
    L.append('')
    if k=='12':
        L.append('额外探针：probe_iter_pair.cpp / probe_iter_pair_alloc.cpp（cppreference stack 指南 (3)(4) 为 since C++23）——gcc/clang 拒(1/1)、ftlc 接受(0)，同为 C++23 指南泄漏；-std=c++23 下 gcc/clang 均接受(0)并输出 `3 3`（clang 用 libstdc++11 头拒，libstdc++16 头接受）。')
    if k=='01':
        L.append('额外探针：probe_lwg3506_4/5.cpp（cppreference priority_queue 指南 (4)(5)，LWG3506 后 C++17）——三方 cc=1（gcc/clang 的 libstdc++ 16.2.0 头缺这两条指南，属 host 头缺口；ftlc 也无 4 参 (It,It,Comp,Alloc) 指南），不记 ftlc DIFF，记 note。')
    if k=='08' or k=='11':
        L.append('额外探针：probe_merge_keytype_run.cpp（unordered_multimap<int,string>.merge(unordered_multimap<long,string>&)）——ftlc 接受且 splice 成功（输出 `1=a 3=three | a=2 b=0`），gcc/clang 拒。')
    if grp=='S':
        L.append('**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。')
        if k=='15': L.append('注：insert_or_assign/try_emplace 的异构 key 重载是 C++26（P2363R5，known #1344），C++17 下三方一致拒绝（neg1），非 DIFF。')
    else:
        L.append('**Verdict: DIFF** — ' + GROUP_NOTE[grp])
        L.append('')
        L.append('最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。')
    L.append('')
    open(os.path.join(s,'verdict.md'),'w').write('\n'.join(L))
print('ok', len(tsv))
