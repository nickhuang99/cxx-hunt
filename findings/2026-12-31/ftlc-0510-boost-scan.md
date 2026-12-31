# FTLC 0.5.10 x64-linux × Boost 1.88 未扫库续扫（HP，2026-12-31 22:0x–22:3x CST）

## 1. 扫描范围与方法
- 源：/tmp/t1204/boost/boost_1_88_0（boost 1.88.0，libs/ 157 库、`libs/*/test/*.cpp` 13,249 个）。
- 0.5.9 已扫 126 个库（`/tmp/t1204/boostres/*.json`），本轮补扫 0.5.9 未扫的库，用 0.5.10 官方 x64（sha 855dd1b0…）。
- 命令：`ftlc -std=c++23 -O0 -DBOOST_NO_AUTO_PTR=1 -I<boostroot> -c <test.cpp>` 对 `g++ 16.2.0 -std=c++23 -O0 -I<root> -c`（同 script `/tmp/t1204/boost_scan510.py`；超时 45s）。
- 注：初版未加 `-pthread`，`BOOST_HAS_THREADS` 在 ftlc 下未定义（`_GLIBCXX_HAS_GTHREADS` 缺失，见既有 #2184）→ contract/circular_buffer 等 160+ 文件全报 `#error Compiler threading support is not turned on`，属已知缺口非新 bug。

## 2. 首轮结果（0.5.10，无 -pthread）
| 库 | n | ftlc 过 | gcc 过 | 差异候选 |
|---|---|---|---|---|
| assert | 21 | 21 | 21 | 0 |
| circular_buffer | 5 | 4 | 5 | 1（thread 宏） |
| cobalt | 33 | 7 | 33 | 26 |
| context | 6 | 5 | 6 | 1 |
| contract | 226 | 6 | 170 | 164（thread 宏） |
| conversion | 5 | 3 | 3 | 0 |
| coroutine | 2 | 1 | 2 | 1 |
| coroutine2 | 1 | 1 | 1 | 0 |
| crc | 6 | 6 | 6 | 0 |
| functional | 1 | 1 | 1 | 0 |
| parameter_python | 1 | 0 | 0 | 0 |
| parser | 37 | 19 | 11 | 14（见 §3） |
| property_map | 6 | 5 | 6 | 1 |
| static_string | 1 | 0 | 1 | 1（见 §3） |
| winapi | 56 | 0 | 0 | 0 |
| phoenix | 264 | 234 | 250 | 16 |
| （xpressive/regex/spirit/thread/geometry/math 扫描中） | | | | |

## 3. 新发现（0.5.10 实测，三家对照）
### A. ftlc ICE：Boost.Parser `string("str")` 触发 signal 11（严重）
- 最小复现 2 行：
```cpp
#include <boost/parser/parser.hpp>
using T = decltype(boost::parser::string("str"));
```
- ftlc 0.5.8 / 0.5.9 / 0.5.10 均 `internal compiler error (signal 11)`（退出码 4）；gcc 16.2.0 rc=0、clang 23.1.8 rc=0。
- 只有 `string(...)` 触发：`#include <boost/parser/parser.hpp>` 单独 rc=0，`decltype(int_)`、`decltype(char_("str"))` 不崩；`auto p = string("a")` 同样崩（-std=c++17/20/23 均崩）。
- 在 Boost 1.88 测试扫描中命中 `libs/parser/test/compile_or_attribute.cpp` 与 `parser_action_with_params.cpp`（同 signal 11）；另 `parser` 库 `cands=14` 里头 9 条是 gcc 在 45s 超时（扫描噪声，非 DIFF），22 个 ftlc 失败中大量与 `parser` 的 `BOOST_PARSER` 编码有关（未逐个定性）。
- godbolt 短链 https://godbolt.org/z/rYEqq8vhb （g162 + clang2318，boost 188；编译 0/0）。
- **提交状态**：2026-12-31 22:24–22:28 UTC 期间 GitHub REST 写入全线 403 `Blocked`（POST /issues 与 POST /issues/*/comments 都试过），**issue 未发出**，复现文本落盘 `/tmp/d19/issue_parser_ice.md`（26 行），待写入恢复后补提。

### B. static_string 1 例 rejects-valid（未最小化）
- `libs/static_string/test/static_string.cpp`：ftlc rc=1 `static_string.hpp:6791 redefinition of member template 'replace'`，gcc rc=0；`#include <boost/static_string.hpp>` 单独 rc=0，`a.replace(a.begin(), a.end(), a.begin(), a.end())` 触发。
- 已尝试 12 条最小化（enable_if 双模板、成员模板重载、const 版本、3 模板参数、out-of-line 顺序等）均未复现；**未最小化，不成 issue**。

### C. phoenix 16 例 rejects-valid（未定性）
- 多为 `call to 'cref'/'ref' ambiguous`（`using boost::phoenix::cref;` 后 cref(i) 与 boost::cref 二义）、`no operator[] for const boost::phoenix::..._gen`、`too many initializers` 等。gcc 16.2.0 全过。
- 未最小化，先记录不提交。

### D. contract 164 例的 `static assertion failed: static invariant member function cannot be mutable`（-pthread 后）
- 加 `-pthread` 后 40 个 contract 样本仍有 32 个 rc=1（`cond_inv.hpp:38/70 static_assert 失败`），gcc 全过；`-DBOOST_CONTRACT_PERMISSIVE` 后改为 `boost/mpl/push_back.hpp:31 expected class body`。未最小化，不成 issue。

## 4. 结论
- 0.5.10 在 Boost 未扫库上的**首个新真 bug 是 Boost.Parser `string("str")` 导致的 ICE（signal 11）**，三家版本对照成立；但 GitHub 写入 403 Blocked 使 issue 提交延后（已落盘草稿）。
- contract/circular_buffer 的 160+ 失败属已知 #2184（libstdc++ gthread 宏未定义），不是新 bug。
- 其余候选（static_string、phoenix、contract 真断言、property_map）均未最小化到可提交程度，记录待办。
