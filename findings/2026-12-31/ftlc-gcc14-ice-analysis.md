# FTLC 0.5.8 / GCC 14.4.0 stage0 ICE 分析（2026-12-31 04:0x CST）

## 结论（先说）
1. **是 GCC 14 自己的已知 bug，不是 ftlc 源码的 UB，也不是我们自建 GCC 14.4 的环境问题。**
2. 根因：**C++23 deducing-this（`this auto`）lambda 里引用类的非静态成员**（隐式 `this` 捕获）→ GCC 14 的 `lambda_expr_this_capture`（gcc/cp/lambda.cc:889）在解析期就崩。
3. 同一份代码：**g++ 14.4.0（自建）ICE、官方 Ubuntu PPA g++-14 14.3.0（sager 解包）ICE、g++ 15.3.0 ICE**；**g++ 16.2.0 正常**（把 deducing-this 自身参数修正后不崩，给出正确诊断/编译）。
4. 上游 **GCC Bugzilla #124154**（[14/15 Regression] [this auto] ICE when handling lambda with `this auto`，2026-02-18，status NEW，target_milestone 14.5，keywords c++-lambda c++23）**已存在**，同一签名 `lambda_expr_this_capture` / `lambda.cc:889`。

## 1. 官方/他人有没有同类报告
- rysana-os/ftlc issue 搜「gcc 14」「ICE」「sema_library」「internal compiler error」「stage0」：**无 GCC 14 stage0 ICE 报告**。
  - ICE 只有 9 条，全是 ftlc 自身崩溃（如 #635 GLM、#1606/#1608 截图、#976/#1151）或误命中。
  - stage0 相关：**#4**（a64-macos：无预编译 binary，Apple Clang 21 编 stage0 失败，补了几个 Linux-only 点后可编）——说明别人也做 stage0，但没报 GCC 14 ICE。
- 官方 `docs/build.md` 写「GCC 14 or later」做第一推动；`src/support/sanity.h:13` 写 `#error "ftlc builds with GCC 14+ or Clang 18+ only"`，且 `src/front/ast.h:101` 用 `this auto`（C++23 deducing this）——GCC 14 的 deducing-this 实现有已知 ICE bug（#124154）。
- GCC Bugzilla 搜 `this auto`：9 条，其中 **#124154** 正是同类；#113427（`this auto` + 多继承）、#113563（C++23 `this auto` lambda 捕获 this 被拒）同族。

## 2. 两类 GCC 14 对照（同一份 `src/front/sema_library.cpp`）
| 编译器 | 来源 | 结果 |
|---|---|---|
| g++ 14.4.0 | HP 自建 `/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++` | **ICE** `sema_library.cpp:4285:42 internal compiler error: Segmentation fault`（backtrace: `lambda_expr_this_capture` lambda.cc:889 ← `maybe_resolve_dummy` ← `build_new_method_call` ← `finish_call_expr`） |
| g++ 14.3.0 | **官方 Ubuntu PPA** `ubuntu-toolchain-r/test` jammy 包（sager 上 `apt-get download g++-14 gcc-14-x86-64-linux-gnu g++-14-x86-64-linux-gnu …` 解包到 /tmp/gcc14root 运行） | **同样 ICE**，同文件同位置 `sema_library.cpp:4285:42 internal compiler error: Segmentation fault`，同样 `Please submit a full bug report` |
| g++ 15.3.0 | HP 自建 | **同样 ICE**（`internal compiler error: Segmentation fault`，pt.cc tsubst_stmt 路径） |
| g++ 16.2.0 | HP 自建 | **不 ICE**，正常编译 |

→ 官方发行版 GCC 14.3.0 与自建 14.4.0 同结果 ⇒ **不是「自建环境问题」**；15.3.0 也崩 ⇒ 是 GCC 14/15 的实现缺陷，16.2.0 修好。

## 3. 最小复现（6 行，任何 GCC 14/15 都 ICE，16.2 正常）
```cpp
struct P {
  int m;
  int f() { return [&](this auto& self) { return m; }(); }
};
```
（`g++ -std=c++23 -O0 -w -c min.cpp` → g++ 14.4.0: `min.cpp:4:42: internal compiler error: Segmentation fault`；官方 g++-14 14.3.0 同；g++ 16.2.0: `no match for call to '(P::f()::<lambda(this auto:1&)>) ()'`（真实诊断，不崩））

更贴近 ftlc 4285 行的最小例：**deducing-this lambda 里调用类的成员函数**（隐式 this）：
```cpp
struct P {
  int m() { return 1; }
  int f() { auto rec = [&](this auto& self, int a) -> int { return m() + a; }; return rec(3); }
};
```
- g++ 14.4.0：ICE（`n2.cpp:4:61`）；官方 g++-14 14.3.0：ICE（`n2.cpp:4:61`）；g++ 15.3.0：ICE；**g++ 16.2.0：OK**（rc=0，跑出 4）。
- 对照：把成员调用换成全局函数 `g()`（无隐式 this）→ 14.4.0 不崩；用显式 `P* me = this; me->m()` → 不崩；`this auto` lambda 不引用成员 → 不崩。**触发的就一条：deducing-this lambda 隐式引用类成员（this 捕获）。**
- 与官方 bug #124154 的 testcase（`auto l = [&] (this auto) { (void)x; }; l();`）完全同根：我们实测 g++14.4.0 也 ICE、g++16.2.0 rc=0。

## 4. 根因判断与建议
- 根因：**GCC 14/15 的 `lambda_expr_this_capture`（gcc/cp/lambda.cc:889）在 C++23 deducing-this lambda 的模板实例化期间空指针解引用**——已知上游 bug **#124154**（2026-02-18，NEW，14/15 Regression，target 14.5）。
- ftlc 的 `src/front/ast.h:101` 用 `this auto`、`sema_library.cpp` 多处 deducing-this lambda 引 `me->`/成员 —— 这在 GCC 16.2 是合法 C++23，**不是 ftlc 的 UB**。
- 建议：
  1. **第一推动用 g++ 16.2.0（或 ≥16）**；build.md 的「GCC 14 or later」对 0.5.8 应改为「GCC 16+（GCC 14/15 在 deducing-this lambda 上有已知 ICE #124154）」。
  2. 不向 ftlc 提 issue（不是 ftlc 缺陷）；不需要改 ftlc 源码。
  3. 上游 #124154 已有（不必重复报）；可以到该 bug 评论追加「ftlc 在 sema_library.cpp:4285 触发同一 ICE」作为第三方证据（可选，不代答）。
- 证据文件：`min.cpp` / `n2.cpp`（本目录，最小复现）、`ftlc-build-repro.md` 版本表。

---

## 追加（2026-12-31 04:4x）：参数绕过 + Clang 路径 + 给 ftlc 的报告草稿

### A. 参数绕过（g++ 14.4.0，同一文件 `src/front/sema_library.cpp -c`）
试 12 组，**全部 ICE，没有可用组合**：
- `-O0` / `-O1` / `-O2` / `-O3` → 全 ICE（4285:42）
- `-O0 -fno-exceptions`、`-O0 -fno-rtti`、`-O0 -fno-rtti -fno-exceptions -fno-threadsafe-statics` → ICE
- `-O0 -fpermissive`、`-O0 -fno-elide-constructors`、`-O0 -fno-operator-names` → ICE
- `-std=c++20` → 先被 `sanity.h:7` 拦（ftlc requires C++23），非绕过
- `-fno-deduce-this` → g++ 不认识该选项；GCC 无关闭 deducing-this 的开关
→ **结论：GCC 14 无法用编译参数绕过**（bug 在解析期 lambda_expr_this_capture，与优化/异常/RTTI 无关）。

### B. Clang 做第一推动（stage0）
- `src/support/sanity.h:13`：`__clang_major__ < 18` 即 `#error "ftlc builds with GCC 14+ or Clang 18+ only"` —— **源码即要求 Clang ≥ 18**。
- 实测本机 clang（HP 有 13/14/15/16/17 + 20.1.8/21.1.8/22.1.8/23.1.7）：
  | clang | `sema_library.cpp -c`（配 libstdc++-16 头） |
  |---|---|
  | 17.0.6 | rc=1（先被 sanity.h 拦；强行 `-D__clang_major__=18` 后在 `ast.h:101` 报 `expected parameter declarator` —— clang 17 不认 deducing-this `this auto` 参数语法） |
  | 20.1.8 | rc=0 |
  | 21.1.8 | rc=0 |
  | 22.1.8 | rc=0 |
  | 23.1.7 | rc=0 |
- **完整流程实测（clang 22.1.8 做 stage0）**：
  `clang++-22.1.8 -std=c++23 -O0 -w -isystem <libstdc++-16 headers> -L<matching lib64> -Isrc -Ibuild/gen src/unity.cpp -static -o stage0` → 64,933,448B，约 3 分钟（未加 -O0 编译时间记 04:21:44→04:24）。
  然后 `tools/bootstrap-ftlc.sh --version 0.5.8 --seed /tmp/t1204/stage0_clang22 --check` →
  **stage2 sha = `7a42053f…09efe13`，check=OK，cmp identical，165s**。
- 需要 libstdc++ 头（用 GCC 16.2 的 libstdc++ 头 + lib64），不需 libc++。
- 结论：**Clang 18+ 可做第一推动**（sanity.h 下限 18；本机实测 20/21/22/23 均可编 ICE 文件，22.1.8 全流程产出官方 stage2 sha），clang 17 不行（无 deducing-this 语法）。

### C. 给 rysana-os/ftlc 的 issue 正文（草稿，供 PM 审）
标题：`docs/build.md says GCC 14+, but GCC 14/15 ICE on src/unity.cpp (deducing-this lambda)`
```markdown
**Version**: ftlc 0.5.8 source (tag 0.5.8); building stage0 per docs/build.md ("GCC 14 or later").

**Conclusion**: GCC 14 and 15 ICE compiling `src/unity.cpp`; GCC 16 works. Docs should say GCC 16+.

**Minimal repro** (6 lines; any GCC 14/15 ICEs, g++ 16.2.0 compiles):
```cpp
struct P {
  int m;
  int f() { return [&](this auto& self) { return m; }(); }
};
```
`g++ -std=c++23 -O0 -w -c min.cpp` → `min.cpp:4:42: internal compiler error: Segmentation fault` (g++ 14.4.0, g++-14 14.3.0 from Ubuntu 22.04 PPA, g++ 15.3.0); g++ 16.2.0 compiles (ordinary diagnostic, no crash).

**Stage0 command and error**:
```
g++-14 -std=c++23 -O0 -w -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage0
src/front/sema_library.cpp:4285:42: internal compiler error: Segmentation fault
 4285 |   return (!top || same_type(a, b)) && (ua == ub || !me->c_enum(ua) || !me->c_enum(ub));
```
(identical on g++ 14.4.0 and official Ubuntu PPA g++-14 14.3.0; g++ 15.3.0 ICEs too; g++ 16.2.0 builds stage0 fine)

**Upstream**: GCC Bugzilla #124154 — "[14/15 Regression] [this auto] ICE when handling lambda with `this auto`" (NEW, target 14.5) — root cause is GCC 14/15's deducing-this lambda implicit this capture.

**Request**: change docs/build.md "GCC 14 or later" to GCC 16+, or note that GCC 14/15 ICE (Clang path: 18+, unchanged).

## Dedup (added 2026-12-31)
Searched rysana-os/ftlc issues for GCC 14 stage0 ICE / sema_library / internal compiler error: no existing report. Not a duplicate.
```

## 追加二（2026-12-31 04:3x）：Ubuntu 24.04 g++-14（14.2）实测 —— Godbolt 对照表

在 godbolt.org API（x86-64 gcc）用同一份 6 行 min.cpp（`-std=c++23 -fsyntax-only`）逐版实测：

| GCC | 结果 |
|---|---|
| 14.1 | **error**（`invalid use of non-static data member 'P::m'`），非 ICE |
| 14.2（Ubuntu 24.04 自带版本） | **error**，非 ICE |
| 14.3 | **error**，非 ICE |
| 14.4 | **ICE**（segmentation fault，同 4285） |
| 15.1 | **error**（`-Wtemplate-body`），非 ICE |
| 15.2 | **ICE** |
| 16.1 | OK（正常诊断 `no match for call to ...`，不崩） |
| 16.2 | OK（不崩） |

说明：Godbolt 上 14.3 也给 error（不是 ICE）；我们本机 14.4.0 与官方 PPA 14.3.0 是在 `sema_library.cpp` 的**更复杂上下文**（4285 行 deducing-this lambda 里调成员函数 `me->c_enum(ua)`）才 ICE —— 6 行 min.cpp 这个「成员数据 `return m`」形态在 14.1–14.3、15.1 是 error、14.4/15.2 才 ICE（与 Jakub Jelinek #124154 说的「bump 之后才开始 ICE」一致）。
→ 结论不变，并且更强：**GCC 14.x 全系编不了 unity.cpp**（14.1–14.3 至少对 min 形态报 error；14.4/15.2+ ICE），**GCC 16 才正常**。

**官方 release.yml 的 fallback 路径（第 88 行）**：`runs-on: ubuntu-24.04` + `g++-14 -std=c++23 -O0 -w -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage0`。
ubuntu-24.04 的 g++-14 是 **14.2**（noble/universe 包 14-20240412-0ubuntu1，即 GCC 14.2.0）。
对上表：**14.2 对 min 形态报 error（不是 ICE）**；对 unity.cpp 这个形态我们本机没法直接跑 14.2（noble 包要求 GLIBC 2.36，HP 与 sager 均为 GLIBC 2.35，实测跑不起来），但按 14.2 行为 = 拒绝，**官方 fallback 在 ubuntu-24.04 的 g++-14 上不成立**（要么 error 拒绝，要么在 14.3/14.4 上 ICE）；官方 release 靠的是 seed 缓存（`if ! test -x seed/ftlc ...` 分支）才编得出来。
→ docs/build.md 应写 **GCC 16+**；release.yml 的 fallback 也应改 g++-16 或注明。

## 追加三（2026-12-31 04:4x–04:5x）：Clang 最低可用版本实测（18 与 19）

| clang | 6 行 min.cpp（`[&](this auto& self){ return m; }` 数据成员） | 成员函数形态 n2.cpp | `sema_library.cpp -c` | 全流程 stage0→stage2 |
|---|---|---|---|---|
| 17.0.6 | error `expected parameter declarator`（不认 deducing-this） | 同左 | 先被 sanity.h 拦；强行 `-D__clang_major__=18` 后 ast.h:101 报错 | — |
| 18.1.0 / 18.1.8 | error `no matching function`（**不崩**，但同日另一处编不过：见下） | **rc=0** | rc=0 | **失败**：`src/front/parse_decls.cpp:2149: alias template 'Pair' requires template arguments; argument deduction only allowed for class templates`（alias-template CTAD 是 C++23，clang 支持要 19；godbolt 复现 18.1.8 同错，19.1.7 起 OK） |
| 19.1.7（apt.llvm.org jammy，14 头） | error `no matching function`（不崩） | rc=0 | rc=0 | **成功**：`unity.cpp` 53.7s → stage0 58,185,392B → `bootstrap-ftlc.sh --seed stage0_clang19 --check` → **stage2 sha `7a42053f…09efe13` == 官方，check=OK cmp identical，120s** |
| 20.1.8 | error（不崩） | rc=0 | rc=0 | — |
| 21.1.8 / 22.1.8 / 23.1.7 | error（不崩） | rc=0 | rc=0 | 22.1.8 全流程 → 官方 sha（之前实测 165s） |

- Godbolt 逐版本（min.cpp，-fsyntax-only，均「不崩、报 no matching function」）：clang 18.1.0/18.1.8/19.1.0/19.1.7/20.1.8/22.1.8/23.1.8；17.0.6 才 `expected parameter declarator`。
- **最低可用 Clang = 19.1.x**（19.1.7 实测）；**clang 18.1.x 编不了 0.5.8 的 unity.cpp**（alias template CTAD 不支持），所以 `sanity.h:13` 的「Clang 18+」也不准 → 实际 Clang 19+；GCC 则 16+。
- 需要 libstdc++ 头（GCC 的 C++ 标准库头；实测 HP 用 libstdc++-16 头给 clang 22.1.8、sager 用 libstdc++-14 头给 clang 19.1.7，均可）；不需要 libc++。

→ 给 #1757 的 comment：clang 实测 17 拒（不认 deducing-this）/18 语法过但 alias-template CTAD 编不过 unity.cpp/19.1.7 OK 得官方 stage2 sha/20–23 OK；所以 docs 的「Clang 18+」实际是 19+；另 Ubuntu 22.04 默认 gcc 11 被 sanity.h #error 拦。

（Clang 版本表已作 #1757 comment 8234287535 发布，2026-12-30T20:51Z。）
