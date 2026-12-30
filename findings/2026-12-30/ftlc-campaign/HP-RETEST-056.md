# FTLC 0.5.6 复测（HP，2026-12-30）

- 0.5.6 构建：从 codeload tar 拿 tag 0.5.6 源（3,078,484B，src/version.h 0.5.6），按 docs/build.md 用 0.5.5 ftlc 编 stage1（19.9s）→ `/tmp/ftlc-0.5.6/build/stage1`（28,044,320B，`ftlc 0.5.6 (x64-linux)`，拷贝到 `/mnt/sda2/clangdev/ftlc/versions/056-stage1-ftlc`）。
- 全量重测：我们 149 条今日 issue（API author:nickhuang99 created:2026-12-30）每条取正文首个代码块，同 std 参数三编译器（0.5.5 / 0.5.6 stage1 / gcc 16.2.0）各编一次。
- **0.5.5 → 0.5.6 状态变化 6 条**：
  - 修好 5 条：#1297（reserve() 无参重载）、#1376（*_range 收 subrange）、#1377（contains(0) 歧义）、#1378（insert(iterator,string)）、#1379（insert_range(int) 运行 abort）→ 均已回帖 verified fixed in 0.5.6。
  - 变差 1 条：#1332（tuple_size<integer_sequence>）0.5.5 rc=0 → 0.5.6 rc=1，但错误是 `expected '(' but found '::'` 且 c++14..c++26 全拒（c++26 本应有 P2590R2 特化，gcc 接受）→ 回帖说明，诊断与 C++26 支持是回归。
- 其余 143 条状态不变（仍 open 的行为一致）。
- **维护者三类通知核对**：
  1. cbrt/long double（thread 28461641747）：被修的是 **#853**（freecodersh 提的 `std::cbrt(long double)` near LDBL_MAX，jrysana 12-30T07:38:59Z 关为 fixed in 0.5.6）；实测 0.5.5 `cbrtl(LDBL_MAX)=-inf`，0.5.6 `1.05962e+1644` 已修。我们今天的 #1374 是「15 个 *l 重载缺失」，0.5.6 复测仍缺（assoc_laguerrel 仍 undeclared），未修 → 在 #1374 留注说明 0.5.6 只修了 cbrt 数值，15 重载仍缺。
  2. reverse_iterator（thread 28427334436）：0.5.6 的容器 rbegin/rend 返回 std::reverse_iterator<iterator> 已修（实测 vector/string/deque/list/map/set 6 类 1 1）。我们的 #1389 是 ranges::rend-before-rbegin 查找顺序 bug，0.5.6 复测仍复现（rc=1）→ 在 #1389 留注说明两件事不同。
  3. static_assert（thread 28440378065 → 本库 #410）：0.5.6 实测 `static_assert(1 + )` rc=1、`S<false>` 失败 rc=1、deleted 函数/missing type/midpoint 混参 全 rc=1（已修）；仍接受的：`static_assert(ai.load()==0)`（非 constexpr 表达式，只 warning -Wstatic-assert-unchecked）与 constexpr initializer_list 迭代器（同样只 warning）→ 在 #410 留评论列明复测结果。
- 回帖清单：#1374 comment 8214764352、#1389 8214765638、#410 8214903523、#1297 8214891796、#1376 8214892774、#1332 8214893816、#1377 8214894715、#1378 8214895953、#1379 8214896956；新 issue #1402（last_spec）。
