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
