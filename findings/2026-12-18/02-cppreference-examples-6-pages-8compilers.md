<!-- doc-class: normative -->
# 12-18 笔记 02：cppreference 缺例子条目补写（6 例，8 编译器实跑）+ 现网真空白核对

## 一、为什么先核「是否真空白」（现网 wikitext 逐页查，不是看本地镜像）

本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp` 有 954 页标 `Reason: no example`
（ranges 193 / container 130 / experimental 109 / io 106 / utility 86 / thread 65 …）。
但**镜像 old（2025-02-09）**，我逐页拉了现网 `action=parse&prop=wikitext` 核对，纠正了两处：

| 页 | 本地镜像 | 现网 wikitext（2026-12-17 现查） |
|---|---|---|
| `cpp/container/stack` | 无 example | `{{example|code=}}` ← **真空白** |
| `cpp/container/queue` | 无 example | **已有 code**（不是空白，不能加） |
| `cpp/container/priority_queue` | 无 example | 已有 code |
| `cpp/container/deque` | 无 example | 已有 code |
| `cpp/language/attributes/optimize_for_synchronized` | 空白 | `{{example\n|code=\n}}` ← 空白 |
| `cpp/utility/expected/bad_expected_access` | 空白 | `{{example\n|code=\n|output=\n}}` ← 空白 |
| `cpp/container/multimap` / `multiset` / `unordered_multiset` / `forward_list` | 空白 | `{{example}}` 空标签（无 code）← 空白 |

**教训**：往 cppreference 加例子前必须现查现网 wikitext，本地镜像已经 outdated。

## 二、6 个例子（都写「体现什么设计目的」，放本会话 artifacts/cppref-draft/）

| 文件 | 页面 | 设计目的（为什么这样写） |
|---|---|---|
| `stack_example.cpp`（41 行） | cpp/container/stack | LIFO —— 用「撤销历史」演示后进的先出；并演示底层容器可换（`stack<int,vector<int>>`） |
| `multimap_example.cpp` | cpp/container/multimap | 同 key 可有多值 —— 电话簿一人多号，`count`/`equal_range` 遍历该 key 全部元素 |
| `forward_list_example.cpp` | cpp/container/forward_list | 单向链表低内存 —— `push_front`/`insert_after`（无 `push_back`）、`sort`/`unique` |
| `bad_expected_access_example.cpp` | cpp/utility/expected/bad_expected_access | `expected::value()` 在持错误时抛 `bad_expected_access`，catch 里 `ex.error()` 取回错误值；标 **requires C++23 `<expected>`**（GCC11/clang17 无 `<expected>` 是标准库未实现，不是 bug） |
| `multiset_example.cpp` | cpp/container/multiset | 有序且保留重复 key —— 词频袋；`count`/`equal_range`/`erase(key)` 删全部同 key |
| `unordered_multiset_example.cpp` | cpp/container/unordered_multiset | 哈希多重集 平均 O(1) —— `count`、`equal_range`、`erase(iterator)` 只删一个同 key 元素 |

每个例子里都有 `assert(...)` 自检（运行即验语义），不是只编译。

## 三、8 编译器实跑（evidence/cppref-examples-matrix8.tsv，6 例 × 8 = 48 格）

```
case                            std    gcc11 gcc14 gcc15 gcc16 clang13 clang17 clang22 clang23
stack_example.cpp               c++20   0     0     0     0     0       0       0       0
multimap_example.cpp            c++20   0     0     0     0     0       0       0       0
forward_list_example.cpp        c++20   0     0     0     0     0       0       0       0
multiset_example.cpp            c++20   0     0     0     0     0       0       0       0
unordered_multiset_example.cpp  c++20   0     0     0     0     0       0       0       0
bad_expected_access_example.cpp c++23   ce    0     0     0     ce      ce      ce      ce
```
（ce = compile-err，原因：`<expected>` 需 C++23，且本机 clang 13/17/22/23 用 libstdc++-11 头无 `<expected>`。）

诚实结论：**只有 stack 与 bad_expected_access 是现网真空白页**（另 4 个是「现网 `{{example}}` 空标签」，
可以作为「补写例子」；queue/priority_queue/deque 已有例子，不写）。

## 四、提交纪律（等操作员注册后）

每次只改 1 个条目 → 先 Show preview → edit summary → 不批量；被管理员保留几天后才报 1 星，不提前记。
不伪造验证码、不与管理员争。

## 五、中文论述：这一批例子要证明什么

**先说清「缺例子」怎么核。** 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209` 里，`Reason: no example`
的页面有 954 个，按目录分：ranges 193、container 130、experimental 109、io 106、utility 86、thread 65、
chrono 50、atomic 33、iterator 28、memory 24、regex 22、filesystem 21、coroutine 18、locale 16，
剩下的零散分布在各处；我们关心的 `language` 目录只有 3 页（constant_expression、if、
attributes/optimize_for_synchronized）。但这份镜像是 2025-02-09 的旧快照，我逐页去现网拉
`action=parse&prop=wikitext` 后，发现自己上轮的一个说法要纠正：当时以为 queue/priority_queue/deque
是空白页，现网它们的 `{{example}}` 里其实已经有完整代码；真正还空着手的是 stack（`|code=` 空）、
attributes/optimize_for_synchronized（`{{example|code=}}` 空）、utility/expected/bad_expected_access
（`|code= |output=` 空），以及 multimap、multiset、unordered_multiset、forward_list 这几页的
`{{example}}` 是没有任何代码内容的空标签。**结论：往 cppreference 加例子之前，必须现场核对现网
wikitext，只凭本地镜像会写错页。**

**好例子不是把 API 调一遍。** 操作员第 4 条经验的要点是：很多 feature 的设计有讲究，是被某个实际用途
逼出来的，例子要把这个用途演出来。我给 stack 写的例子不是 `push/pop` 演示一遍就完，而是用一个「撤销
历史」的场景（open→edit→save 后 top 是 save，pop 掉 save 回到 edit），顺带演示底层容器参数
`std::stack<int, std::vector<int>>` 可以换，因为它要说明的是「LIFO 和可换底层容器」这两条设计；给
multimap 写的是「一个人多个电话号码」，用 count 与 equal_range 说明同 key 多值要怎么遍历；给
forward_list 写的是「只在已知位置插入、不用省尾部」，演示 push_front 与 insert_after 并 sort/unique；
给 multiset 写的是「词频袋」，演示 count/equal_range 与 erase(key) 删全部同 key；给
unordered_multiset 写的是哈希多重集，并且**专门演示 erase(iterator) 只删一个同 key 元素**、与
erase(key) 删全部相对照——这正是该容器容易错的点；给 bad_expected_access 写的是 expected 持错误时
value() 抛异常、在 catch 里用 ex.error() 取回原错误值，并明确标注「需要 C++23 的 <expected>，
GCC11/clang17 缺这个头是标准库还没实现，不是编译器 bug」。

**实测结果与边界。** 6 个例子各带 assert 自检（运行时验证，不只是能编译），跨 8 个编译器：前 5 个在
glibc、libstdc++ 与四家 GCC、四家 clang 上全部运行 rc=0；bad_expected_access 只有 gcc14.4/15.3/16.2
三家运行 rc=0，gcc11 与四家 clang 因标准库头缺 <expected> 而编译失败（我在例子的首行注释里写明了这一点），
因此它提交时应当带 std=c++23 的标注。**这组数字的意义不在「跑了多少」，而在证明每个例子既能在标准
要求的版本下通过、也能在旧版本下给出可预期的失败原因**，而不是拿一台机器的 rc 当天下结论。

**提交纪律。** 账户由操作员本人注册；在我拿到验证邮件之前不动手改页面。之后每次只改 1 个条目、
先 Show preview、写 edit summary、不批量，被管理员保留若干天后才把它报成 1 星，我不会提前记星。
不伪造验证码、不与管理员争辩、不在未核实现网 wikitext 的页面上动手。
