# WORKER BRIEF · FTLC 12-31 批 · 库未测成员页实测（wave-1 · 段 5/8：lib-051..lib-063）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）与 `PLAN.md` §19-§21。

本段包含 13 个 batch、共 260 个 cppreference **库成员页**（来源 matrix/untested-100-batches.tsv，已按优先级 C++26→23→20→17→14→11 排序；每 batch 20 页 ==== 20 个成员页/章节）。
**标准版本以 batch 的 std 列为准**（`-std=c++26/-std=c++23/-std=c++20/-std=c++17/-std=c++14/-std=c++11 -O0`，三方一律）。

## 待测 batch 清单
| batch_id | std | 页数 | 页面 |
|---|---|---|---|
| lib-051 | C++11 | 20 | identifier with special meaning/final,identifier with special meaning/override,algorithm/iota,memory/uninitialized copy n,memory/allocator traits,memory/allocator arg,memory/gc/declare reachable,memory/gc/undeclare reachable,memory/gc/declare no pointers,memory/gc/undeclare no pointers,memory/gc/pointer safety,memory/gc/get pointer safety,memory/shared ptr,memory/weak ptr,memory/enable shared from this,memory/bad weak ptr,memory/default delete,memory/new/get new handler,memory/new/bad array new length,memory/addressof |
| lib-052 | C++11 | 20 | memory/allocator arg,utility/piecewise construct,filesystem,thread/get id,thread/yield,thread/sleep for,thread/sleep until,thread/mutex,thread/recursive mutex,thread/timed mutex,thread/recursive timed mutex,thread/lock,thread/lock guard,thread/unique lock,thread/once flag,thread/call once,thread/try lock,thread/lock tag,thread/condition variable,thread/condition variable any |
| lib-053 | C++11 | 20 | thread/notify all at thread exit,thread/cv status,thread/promise,thread/future,thread/shared future,thread/packaged task,thread/launch,thread/future status,thread/future error,thread/future category,thread/future errc,atomic/atomic flag,atomic/atomic init,atomic/ATOMIC VAR INIT,atomic/ATOMIC FLAG INIT,atomic/memory order,atomic/kill dependency,atomic/atomic thread fence,atomic/atomic signal fence,atomic/atomic store |
| lib-054 | C++11 | 20 | atomic/atomic load,atomic/atomic exchange,atomic/atomic compare exchange,atomic/atomic fetch add,atomic/atomic fetch sub,atomic/atomic fetch and,atomic/atomic fetch or,atomic/atomic fetch xor,atomic/atomic is lock free,atomic/atomic flag test and set,atomic/atomic flag clear,regex,standard library/decay-copy,algorithm/all any none of,algorithm/find,algorithm/copy,algorithm/copy n,algorithm/move,algorithm/move backward,algorithm/random shuffle |
| lib-055 | C++11 | 20 | algorithm/partition copy,algorithm/is partitioned,algorithm/partition point,algorithm/is sorted,algorithm/is sorted until,algorithm/is heap,algorithm/is heap until,algorithm/minmax,algorithm/minmax element,algorithm/is permutation,locale/isblank,locale/isblank,locale/wstring convert,locale/wbuffer convert,locale/codecvt utf8,locale/codecvt utf16,locale/codecvt utf8 utf16,locale/codecvt mode,header/cstdint,header/initializer list |
| lib-056 | C++11 | 20 | header/system error,header/scoped allocator,header/type traits,header/ratio,header/tuple,header/typeindex,header/array,header/forward list,header/unordered map,header/unordered set,header/cuchar,header/regex,header/cfenv,header/random,header/chrono,header/cinttypes,header/atomic,header/condition variable,header/future,header/mutex |
| lib-057 | C++11 | 20 | header/thread,header/codecvt,header/ccomplex,header/ctgmath,header/cstdalign,header/cstdbool,chrono/time point,chrono/system clock,chrono/steady clock,chrono/high resolution clock,iterator/move iterator,iterator/make move iterator,iterator/prev,iterator/next,memory,types/is lvalue reference,types/is rvalue reference,types/is member pointer,types/is member object pointer,types/is member function pointer |
| lib-058 | C++11 | 20 | types/is const,types/is volatile,types/is empty,types/is polymorphic,types/is abstract,types/is trivial,types/is trivially copyable,types/is standard layout,types/is literal type,types/is pod,types/is signed,types/is unsigned,types/integral constant,types/is constructible,types/is default constructible,types/is copy constructible,types/is move constructible,types/is assignable,types/is copy assignable,types/is move assignable |
| lib-059 | C++11 | 20 | types/is destructible,types/has virtual destructor,types/is same,types/is convertible,types/is base of,types/alignment of,types/rank,types/extent,types/remove cv,types/add cv,types/make signed,types/make unsigned,types/remove reference,types/add reference,types/remove pointer,types/add pointer,types/remove extent,types/remove all extents,types/aligned storage,types/aligned union |
| lib-060 | C++11 | 20 | types/decay,types/result of,types/conditional,types/common type,types/underlying type,types/enable if,types/integral constant,error/exception ptr,error/make exception ptr,error/current exception,error/rethrow exception,error/nested exception,error/throw with nested,error/rethrow if nested,error/get terminate,error/error category,error/generic category,error/system category,error/error condition,error/errc |
| lib-061 | C++11 | 20 | error/error code,error/system error,locale,regex/basic regex,regex/sub match,regex/match results,regex/regex match,regex/regex search,regex/regex replace,regex/regex iterator,regex/regex token iterator,regex/regex error,regex/regex traits,regex/syntax option type,regex/match flag type,regex/error type,regex/ecmascript,utility/tuple/tuple element,named req,named req |
| lib-062 | C++11 | 20 | named req/NumericType,types/integral constant,utility/tuple/tuple size,utility/pair/tuple size,utility/functional/is bind expression,utility/functional/is placeholder,named req,named req/PODType,named req/BitmaskType,named req/CharTraits,named req/AssociativeContainer,named req/Swappable,named req/CopyAssignable,named req/DefaultConstructible,utility/functional/bind,utility/functional/reference wrapper,container/multiset/begin,container/multiset/end,container/multiset/rbegin,container/multiset/rend |
| lib-063 | C++11 | 20 | container/multiset/emplace,container/multiset/emplace hint,container/multiset/begin,container/multiset/end,container/multiset/rbegin,container/multiset/rend,container/multiset/emplace,container/multiset/emplace hint,container,container/array/get,container/array/swap2,container/vector/begin,container/vector/end,container/vector/rbegin,container/vector/rend,container/vector/emplace,container/vector/emplace back,container/vector/begin,container/vector/end,container/vector/rbegin |

## 每个 batch 的固定做法（与之前 92 个 batch 相同，继承既有约定）
1. 从本地 cppreference 镜像读页面（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/PAGE.html`），读懂语义与「since」版本，再写用例。
2. 每成员一个最小但**穿透性**用例（典型用法 + 边界/反例），用 FTLC 内嵌库实测（std 头不来自 libstdc++）；不要 hello world。
3. 三方实测：ftlc `/mnt/sda2/clangdev/ftlc/bin/ftlc`（FTLC_NOCACHE=1）、gcc 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（需 LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）、clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`，clang 用 gcc16 头：`-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -L/mnt/sda1/gccdev/install/lib64 -lstdc++`。若该页需要额外库（如 `-lm`、`<execution>`），按需加。
4. 判定四态：`支持` / `拒绝` / `ftlc-unsupported` / `DIFF`。DIFF 必须写：最小复现文件 `repro_min.cpp`、gcc/clang 期望输出、ftlc 实际输出首行、ISO 条文或 cppreference 页面路径、GitHub 查重（search API `repo:rysana-os/ftlc is:issue <kw>`，记录命中）与 `dedup-search.txt`。
   已知家族不重提（#701 FTM 宏、#1044/#1142 约束、#1365/#1371/#1373 版本门、#1413-1416、#1522、#1593-1599 等）——查重后命中就在 note 里写 known #N。
5. 落盘（每 batch）：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/<batch_id>/<slug>/` 下 `case.cpp`、`cmd.txt`、`result.txt`、`verdict.md`（DIFF 另加 repro_min.cpp / probe_*.cpp / dedup-search.txt / issue-draft.md）；批次汇总 `batch-result.tsv`（列：feature_id<TAB>feature<TAB>paper<TAB>gcc_cc<TAB>clang_cc<TAB>ftlc_cc<TAB>run_same<TAB>verdict<TAB>note），行数 = 20。
6. 完成后 git 提交（cxx-hunt，`git add` 单文件/逐目录，`git status --porcelain` 干净）并把 `batch-result.tsv` 绝对路径写进 deliverable。

## 资源（本地，勿访问官网 cppreference）
- cppreference 镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 工具：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tools/`（run3.sh、create_issue.py、ftlc-diff.sh）；compilers `/home/nick/work/cxx-hunt/tools/compilers.sh`
- 沙盒：`export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX)`；禁写源码树与共享目录
- 硬盘余量：/home 216G 空、/ 124G 空，够用；单 worker 用完删 /tmp 沙盒

## 验收口径（HP 验收）
- 本段每个 batch 的 batch-result.tsv 行数 = 20，无遗漏；每条有 case.cpp + result.txt；
- DIFF 有 repro_min + 查重 + verdict.md；新 candidate 有 issue-draft.md（HP 复核后由 HP 提 issue，worker 不自行提 issue）；
- 不编数字；没跑完写 `not_run` + 原因；
- 提交后在 deliverable 写 batch-result.tsv 绝对路径与 commit sha。
