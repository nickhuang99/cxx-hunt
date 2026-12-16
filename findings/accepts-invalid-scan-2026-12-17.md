<!-- doc-class: normative -->
# 12-17 换方向扫描：官方称「未支持」而本机实测接受（14 特征 × 7 编译器）

**方向**：12-16 扫的是「官方称支持、实测拒绝」→ 0 候选；今天反向扫「clang 官方 cxx_status 页标 No」
的特征，用 4 GCC + 3 clang 实测。

**来源**：`/mnt/sda1/work.../cxx-hunt/tools/godbolt-local/assets/clang-cxx-status.html` 里
`class="none"` + `No` 的行（45 行），挑出能写成最小可编译用例的 14 个（P0085R5/P2686R5/P0588R1/
P2752R3/P3068R6/P3822R2/P2582R1/P2590R2/P1467R9/P3865R3/P2243R0/P2953R5/P2843R3/P3424R2）。
用例与脚本：`cand/`（14+ 实验变体 24 个 .cpp，`run2.sh` 带 `-pedantic-errors`）。
（注：原始文件在工作会话 artifacts/cand1217，已随本 report 附 `cand/` 转发。）

## 矩阵（-std=c++26 -pedantic-errors -fsyntax-only ⇒ rc）

| case | GCC11.4 | GCC14.4 | GCC15.3 | GCC16.2 | clang13 | clang17 | clang23.1.7 |
|---|---|---|---|---|---|---|---|
| c01-p0085r5 (0o octal) | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| c02-p2686r5 (constexpr SB) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| c03-p2582r1 (CTAD inherited ctor) | 1 | 0 | 0 | 0 | 1 | 1 | 1 |
| c04-p2590r2 (std::start_lifetime_as) | 1 | 1 | 1 | 0 | 1 | 1 | 1 |
| c05-p0588r1 (DR11 implicit lambda capture) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| c06-p1467r9 (extended float) | 1 | 0 | 0 | 0 | 1 | 1 | 1 |
| c07-p2752r3 (static storage braced init) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| c08-p3068r6 (constexpr exceptions) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| c09-p2843r3 (preproc errors) | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| c10-p2953r5 (restricted defaulted op=) | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| c11-p3822r2 (conditional noexcept) | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| c12-p3424r2 (throwing dealloc) | 0 | 0 | 0 | 0 | 1 | 1 | 1 |
| c13-p3865r3 (CTAD template template param) | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| c14-p2243r0 (language linkage templates) | 1 | 1 | 1 | 1 | 1 | 1 | 1 |

### 判定
- **对 clang 官方 No 的 14 个特征：clang 23.1.7 全部「拒绝或接受」与其 No 声明一致**，没有一个
  「官方 No 而 clang 接受」的 rc。→ clang 侧 0 候选。
- **注意** c12 P3424R2：**GCC 16.2 实测 rc=0（接受）而 GCC 官方 cxx-status 称该特性从 GCC 17 起**
  （`gcc-cxx-status.html` 里 `P3424R2 | 17`）。这是「GCC 声称未支持却接受」的**唯一候选**。
  - 标准依据：C++26 的 P3424R2「Deallocation functions with throwing exception specification are ill-formed」；
    当前本地标准草稿（2020 版）[basic.stc.dynamic.deallocation]/4 仍只写「If a deallocation function
    terminates by throwing an exception, the behavior is undefined」→ 条文已被 P3424 改动，本地草稿不含新文。
  - 实测：`void operator delete(void*) noexcept(false);` GCC 11.4/14.4/15.3/16.2 全 rc=0，
    clang 13/17/23.1.7 全 rc=1（`exception specification in declaration does not match previous declaration`）。
  - 判定：GCC 16.2 接受该 ill-formed 声明而 GCC 官方称 17 才支持 → 原记「GCC accepts-invalid 候选 1 个」。

  > **更正（2026-12-16 晚，本机现查）：该候选已证伪，降级为非 bug。**
  > - Bugzilla **125833** `[C++29] P3424R2, Deallocation functions with throwing exception specification are ill-formed`
  >   = **RESOLVED FIXED**（Marek Polacek 提，Jakub Jelinek 2026-07-17 实现，commit `57ecb9897`，comment "Implemented for 17.1"）。
  > - 本机 `/mnt/sda1/gccdev/gcc17-build/gcc/xg++ -B<build>/gcc -std=c++29 -fsyntax-only`（master 17.0.0）→ **rc=1** 正确报
  >   `deallocation function 'void operator delete(void*)' declared possibly throwing`；`-std=c++2d` 亦 rc=1。
  >   而 c++23/c++26 下 11.4/14.4/15.3/16.2/17 全部 rc=0 接受 → 是「新规则只在实现的那版开始报错」的正常行为，不是 accepts-invalid。
  > - 附：gcc17 的 `xg++` 必须带 `-B/mnt/sda1/gccdev/gcc17-build/gcc/` 才能找到它自己的 cc1plus（否则 posix_spawnp 找不到）。
  > - **结论：P3424R2 候选 弃；12-17 本批「官方称未支持却接受」候选 = 0。**

### 额外发现（clang 22/23 的 constexpr structured binding codegen 断言崩溃）

`constexpr auto [x,y] = s;`（C++26 P2686R5 的聚合型 constexpr structured binding，clang 22 起
partial 实现）：
- `-fsyntax-only` rc=0（23.1.7 与 22.1.8 均接受）
- **`-c` 真实代码生成时触发断言崩溃**：
  - clang 23.1.7（assertions ON）：`CGExpr.cpp:3715 EmitDeclRefLValue ... "Should not use decl without
    marking it used!"` rc=134（Aborted），-O0/-O2/-S/-emit-llvm 全崩
  - clang 22.1.8（assertions ON）：`CGExpr.cpp:3509` 同一断言，rc=1
  - clang 13–21：rc=1（拒绝 `constexpr auto [x] = s;`，与该特性 22 才 partial 实现一致）
  - GCC 11.4/14.4/15.3/16.2：rc=0 且实跑得 rc=1（`return x`，语义正确）
- 触发条件（已二分）：`x` 被使用（`return x`）时崩；`x` 未使用（c15b）rc=0；
  `static constexpr S s` 也崩（c17）；非 constexpr 绑定（普通 `auto [x]`）不崩。
- 上游归属：clang 的 P2686R5 partial 实现是 PR #160337（2025-09-24 合并），issue #214006
  （"Mark P2686R5 as partial implemented"）2026-08-04 仍 open；issue 164150/186594 是已修的
  bad-codegen（不同断言）。此断言崩溃未搜到上游 issue（search: "Should not use decl without
  marking it used" + structured → 0 相关命中；52954 是另一个 operator& 触发案例）。
- **判读**：clang 22/23 对「官方称未支持的 C++26 特性」给出接受却 codegen 断言崩 —— 属
  「accepts-invalid + crash-on-codegen」强候选，但需断言是否 assert-only（本地无 release 23 可测，
  官方二进制 12-15 已删）；须在提交前与上游核对。

**汇总**：扫 14 个特征（clang 官方 No），7 编译器 × 14 = 98 格；
- clang 侧「官方 No 而接受」rc 候选 **0**（14 个全部按官方 No 拒绝或按 partial 接受并崩）；
- GCC 侧「官方称未支持却接受」候选 **0**（原 P3424R2 候选 12-16 晚已证伪→非 bug，见上更正框；Bugzilla 125833 RESOLVED FIXED 17.1）；
- 额外：clang 22/23 的 constexpr structured binding codegen 断言崩溃（1 个强候选，待上游查重）。
