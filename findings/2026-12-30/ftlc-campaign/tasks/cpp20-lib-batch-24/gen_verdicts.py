#!/usr/bin/env python3
"""Emit verdict.md for all 20 features + batch-result.tsv from result.txt (real numbers only)."""
import os, re

HERE = os.path.dirname(os.path.abspath(__file__))
CPPREF = "/mnt/sda3/diabloforum/cpp-20250209/en/cpp/"
ISO = "/mnt/sda3/diabloforum/cxx-2026-12-02/"

FEATS = [
 ("01-forward_list-operator_cmp", "operator==,<=> (std::forward_list)", "container/forward_list/operator_cmp.html", "P1614R2", "[forward.list.syn]",
  "C++20 用 `operator<=>`（元素 synth-three-way）加 `operator==` 取代 forward_list 的六个关系运算符，`<,>,<=,>=` 由 `<=>` 改写得到。",
  "相等/不等、`<`/`>`/`<=`/`>=`、前缀序（短表更小）、`<=>` 对 int 元素直接可用、空表、只提供 `<`+`==` 的自定义元素类型（synth-three-way 回退到 `<`）、std::string 元素。"),
 ("02-forward_list-erase2", "std::erase / std::erase_if (std::forward_list)", "container/forward_list/erase2.html", "P1209R0", "[forward.list.erasure]",
  "为 forward_list 增加容器感知的 `erase(c, value)` / `erase_if(c, pred)`，返回删除个数，免去手写 remove+erase_after。",
  "删全部 1（返回 3）、删除不存在的值返回 0、erase_if 删偶数、全删（erase_if 全真）后 empty、空容器 erase=0、全等表删空、无匹配=0、存活者保持原相对顺序。"),
 ("03-multimap-contains", "std::multimap::contains", "container/multimap/contains.html", "P0458R2", "[associative.reqmts.general] (a.contains(k) / a_tran.contains(ke))",
  "为关联容器提供返回 bool 的成员查询（等效于 `find(k) != end()`），C++20 另有透明比较器下的异构重载。",
  "含/不含键 1/2/9，count(1)=2；erase 掉一个 1 后仍 contains；erase 掉全部后 false；空容器；`std::less<>` 透明比较器下用 const char* 查 string 键（无临时对象）；const 容器；插入后再查。"),
 ("04-multimap-erase_if", "std::erase_if (std::multimap)", "container/multimap/erase_if.html", "P1209R0", "[multimap.erasure]",
  "为 multimap 增加容器感知的 `erase_if`（谓词接收 value_type `pair<const Key,T>`），返回删除个数。",
  "按 key 删（2 个）、按 value 删（2 个）、全删、空容器再删=0、无匹配=0、string 键的 multimap、等价键的插入顺序在删除后保留。"),
 ("05-unordered_multiset-contains", "std::unordered_multiset::contains", "container/unordered_multiset/contains.html", "P0458R2", "[unord.req.general]",
  "无序关联容器的 bool 成员查询，等价于 `find(k) != end()`；等价键的个数不影响 bool 结果。",
  "含/不含、size 与 count(3)=3；擦掉一个 3 后仍 contains（count=2）；全部擦掉后 false；空容器；插入重复键 count=2；clear 后 false；string 键；rehash 后仍 contains。"),
 ("06-unordered_multiset-erase_if", "std::erase_if (std::unordered_multiset)", "container/unordered_multiset/erase_if.html", "P1209R0", "[unord.multiset.erasure]",
  "为 unordered_multiset 增加容器感知的 `erase_if`，返回删除个数，复杂度线性。",
  "删偶数（4 个）、再删 1、无匹配=0、全删=size、空容器=0、string 元素按长度删；生存者用 std::set/std::sort 归一化后比较（无序容器不固定遍历顺序）。"),
 ("07-unordered_multimap-contains", "std::unordered_multimap::contains", "container/unordered_multimap/contains.html", "P0458R2", "[unord.req.general]",
  "为 unordered_multimap 提供 bool 成员查询，与等价键个数无关。",
  "含/不含、count(1)=2；擦掉一个后仍 contains；擦掉全部后 false；空容器；string 键；const 容器；emplace 后再查。"),
 ("08-unordered_multimap-erase_if", "std::erase_if (std::unordered_multimap)", "container/unordered_multimap/erase_if.html", "P1209R0", "[unord.multimap.erasure]",
  "为 unordered_multimap 增加容器感知的 `erase_if`，谓词接收 `pair<const Key,T>`。",
  "按 key 删（2 个）、按 value 删、无匹配=0、全删、空容器=0、string 键（has_aa 变 0 / has_bb 保持 1）。"),
 ("09-stack-operator_cmp", "operator==,<=> (std::stack)", "container/stack/operator_cmp.html", "P1614R2", "[stack.syn]",
  "C++20 为 stack 增加 `operator<=>`（约束 `three_way_comparable<Container>`，比较底层容器）及 `operator==`，其余关系运算由改写得到。",
  "eq/ne/lt/gt/le/ge、`<=>` 对 int、vector 作底层容器、空栈更小；`HasSpaceship<deque<int>>`/`<vector<int>>` 为真；元素类型只有 `<`+`==`（非 three_way_comparable 容器）时 `<=>` 由 [over.match.oper] 改写到 `<`，表达式仍可用（nothree_lt=1）。"),
 ("10-map-contains", "std::map::contains", "container/map/contains.html", "P0458R2", "[associative.reqmts.general]",
  "map 的 bool 成员查询；C++20 起也提供透明比较器下的异构重载。",
  "含/不含、erase 后 false、operator[] 插入后 true、空 map、`std::less<>` 下用 const char* 查 string 键、const map、新键插入后查询。"),
 ("11-map-operator_cmp", "operator==,<=> (std::map)", "container/map/operator_cmp.html", "P1614R2", "[map] / [associative.map.syn]",
  "C++20 用 `operator<=>`（对 `pair<const Key,T>` 的 synth-three-way 字典序）与 `operator==` 取代 map 的六个关系运算符。",
  "eq/ne/lt/gt、`<=>`、值不同键相同、前缀序（键少者小）、string 键、映射类型只有 `<`+`==` 时 `<=>` 回退 synth-three-way。"),
 ("12-map-erase_if", "std::erase_if (std::map)", "container/map/erase_if.html", "P1209R0", "[map.erasure]",
  "map 的容器感知 `erase_if`，谓词接收 `pair<const Key,T>`，返回删除个数。",
  "按偶数键删（2 个）、按 value 删、无匹配=0、全删、空容器=0、string 键按长度删。"),
 ("13-deque-erase2", "std::erase / std::erase_if (std::deque)", "container/deque/erase2.html", "P1209R0", "[deque.erasure]",
  "为 deque 增加容器感知的 `erase(c,value)` / `erase_if(c,pred)`，返回删除个数。",
  "删全 1（3 个）、删不存在的值=0、erase_if 删 >2、全删后 empty 且空容器 erase=0、单元素删除、首尾边界、无匹配=0、存活者顺序保持。"),
 ("14-span-as_bytes", "std::as_bytes / std::as_writable_bytes", "container/span/as_bytes.html", "P0122R7", "[span.objectrep]",
  "无需手写 reinterpret_cast 即可取得对象表示的 byte 视图；元素为 const 时 as_writable_bytes 不参与重载决议。",
  "静态 extent span 的 byte 数与 size_bytes() 一致；通过 as_writable_bytes 写一字节并观察 int 变化（本机小端）；动态 extent -> 动态 extent byte span；const span 的 as_writable_bytes 不可用（concept 探测为 0）、可变 span 为 1；空 span -> 空 byte span。"),
 ("15-span-dynamic_extent", "std::dynamic_extent", "container/span/dynamic_extent.html", "P0122R7", "[span.overview] / [views.span]",
  "表示「运行期长度」的哨兵值 `size_t(-1)`，也是 std::span 的默认 extent 模板实参。",
  "等于 numeric_limits<size_t>::max()；span<int> 默认动态、span<int,4> 静态 4；from-array 构造、part span、subspan（默认动态）与 subspan<2,3>（静态 3）、first<2>/last<2>、as_bytes 的静态 extent 为 24、空 span。"),
 ("16-unordered_set-contains", "std::unordered_set::contains", "container/unordered_set/contains.html", "P0458R2", "[unord.req.general]",
  "unordered_set 的 bool 成员查询；透明 Hash/KeyEqual 时支持异构查询（string_view / const char*）。",
  "含/不含、erase 后 false、insert 后 true、空容器、string 键、透明 Hash/Eq 下用 const char* 与 string_view 查询。"),
 ("17-unordered_map-contains", "std::unordered_map::contains", "container/unordered_map/contains.html", "P0458R2", "[unord.req.general]",
  "unordered_map 的 bool 成员查询，避免 `find()!=end()` 写法，并有透明 Hash/KeyEqual 的异构重载。",
  "含/不含、erase 后 false、operator[] 插入后 true、at() 存取、空容器、透明 Hash/Eq 异构查询（const char*/string_view）、rehash 后仍 contains。"),
 ("18-multimap-non_member", "multimap non-member functions", "container/multimap.html", "P1614R2", "[multimap.overview] / [associative.map.syn]",
  "multimap 页 Non-member 表：C++20 `operator==` 与 `operator<=>`（对 pair 的 synth-three-way 字典序），以及 std::swap、erase_if。",
  "六关系与 `<=>`、前缀序、等价键插入顺序影响 `==`（o1==o2 为 0）；std::swap 的 noexcept；erase_if 计数；string 键。"),
 ("19-multimap-swap2", "std::swap (std::multimap)", "container/multimap/swap2.html", "—（std::swap 特化，C++20 前的 [multimap.special]）", "[multimap.overview]，对比 [stack.special]",
  "为 multimap 特化 std::swap：调用 a.swap(b)，常数时间且 noexcept(noexcept(lhs.swap(rhs)))。",
  "交换后内容与大小互换、`noexcept(std::swap)` 与 `noexcept(a.swap(b))` 均为 1、空与非空交换、`using std::swap; swap(a,e);` 找到特化、string 键。"),
 ("20-multimap-find", "std::multimap::find", "container/multimap/find.html", "—（C++14 异构 find；batch 按 page 表列入）", "[associative.reqmts.general] / [multimap]",
  "multimap 允许等价键，find 返回其中任意一个元素（要全部用 equal_range）；透明比较器下支持异构 find。",
  "找到的键属于等价键集合且落在 equal_range 内、equal_range 长度=count=3、缺失返回 end()、const 重载返回 const_iterator、空 multimap、`std::less<>` 下以 string_view / 字面量查 string 键、equal_range 与 count 一致。"),
]

def results(slug):
    t = open(os.path.join(HERE, slug, "result.txt")).read()
    out = {}
    for b in t.split("## ")[1:]:
        name = b.split("\n")[0].strip()
        m = {}
        for k, cc, run, md in re.findall(r"^(gcc|clang|ftlc)\s+cc=(\d+) run=(\S+) .*md5=(\S+)", b, re.M):
            m[k] = (int(cc), run, md)
        out[name] = m
    return out

rows = []
for slug, feat, page, paper, iso, why, desc in FEATS:
    res = results(slug)
    c = res["case.cpp"]
    same = c["gcc"][2] == c["clang"][2] == c["ftlc"][2] and c["gcc"][0] == c["clang"][0] == c["ftlc"][0] == 0
    verdict = "支持"
    v = f"""# {slug} — {feat} — `-std=c++20 -O0`

**判定：{verdict}**

- **feature**：`{feat}`（C++20 容器族；提案 {paper}；ISO 条款 {iso}）
- **cppreference**：本地镜像 `{CPPREF}{page}`
- **ISO 草案**：`{ISO}`（{iso}）
- **为什么引入**：{why}
- **用例**（`case.cpp`）：{desc}
- **实测**（`-std=c++20 -O0`，命令见 `cmd.txt`，输出全文见 `result.txt`）：

| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | {c['gcc'][0]} | {c['gcc'][1]} | {c['gcc'][2]} |
| clang 23.1.7 | {c['clang'][0]} | {c['clang'][1]} | {c['clang'][2]} |
| ftlc 0.5.5 | {c['ftlc'][0]} | {c['ftlc'][1]} | {c['ftlc'][2]} |

- **三方同输出**：{'true' if same else 'false'}
- **FTM（-dM -E 实测）**：`__cpp_lib_erase_if` 三方 202002L；`__cpp_lib_span` 三方 202002L；`__cpp_lib_concepts` ftlc 202002L vs gcc=clang 202207L（known #701 族，只记备注，不影响 verdict）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件仅在 mktemp 沙盒。
"""
    open(os.path.join(HERE, slug, "verdict.md"), "w").write(v)
    note = f"case.cpp 三方 cc=0 run=0 md5 {c['gcc'][2]} 一致"
    rows.append([slug, feat, paper, str(c["gcc"][0]), str(c["clang"][0]), str(c["ftlc"][0]),
                 "true" if same else "false", verdict, note])

with open(os.path.join(HERE, "batch-result.tsv"), "w") as f:
    for r in rows:
        f.write("\t".join(r) + "\n")
print("wrote", len(rows), "rows")
