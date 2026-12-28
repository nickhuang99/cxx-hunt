# 替换文本：weekday_last operator<<（在现页上）与 atomic::fetch_max（现页已被 Cubbi 重写）

PM 要求：不直接提交，先给「差异 old=>new」。

## 1. cpp/chrono/weekday_last/operator_ltlt — 现页仍是我的 example（revid 193144 = 我的 193078 去掉 `|p=true` 一行）

现页 wikitext（193144，Cubbi 2026-12-26T23:28:51Z，1300B）与 193078 的差 = 仅删一行 `|p=true`，example 逐字未变（diff 已核对）。

old（现页 example 块）:
```
{{example
|code=
#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    std::cout << weekday_last{Friday} << '\n'   // Fri[last]
              << weekday_last{Monday} << '\n';  // Mon[last]
}
|output=
Fri[last]
Mon[last]
}}
```

new:
```
{{example
|code=
#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    std::cout << weekday{Friday} << '\n'          // Fri: no "[last]" suffix
              << weekday_last{Friday} << '\n'     // Fri[last]: the last Friday of a month
              << weekday{8} << '|' << weekday_last{weekday{8}} << '\n';  // invalid value
}
|output=
Fri
Fri[last]
8 is not a valid weekday|8 is not a valid weekday[last]
}}
```

依据（g++16.2 -std=c++20 -O1，wl_new.cpp，原始输出见 5w1h-evidence/outputs-5w1h-v2.txt）：
```
Fri
Fri[last]
8 is not a valid weekday|8 is not a valid weekday[last]
```
- 对照 1：weekday vs weekday_last（有/无 [last]）→ 规范 §二.2「有对照」
- 对照 2：无效值 weekday{8}（[time.cal.wd.overview]/1 允许 0..6 之外；formatter 打 "is not a valid weekday"）
- 语言门槛 C++20；只用 <chrono> <iostream>，无 <format> 依赖（避免 clang/libstdc++-11 没 chrono formatter 的问题）。
- edit summary 建议: "Example: contrast weekday vs weekday_last and an invalid weekday (operator<< uses format {:L}[last])"

## 2. cpp/atomic/atomic/fetch_max — 现页 example 已是 Cubbi 重写（193123，2026-12-26T22:45:46Z，"something that actually needs atomicity"）

事实（API 回读 relist 确认）：
```
193123 2026-12-26T22:45:46Z Cubbi 4902 /* Example */ something that actually needs atomicity
193089 2026-12-26T22:05:19Z Nickhuang99 4679 Add example (fetch_max/fetch_min)
192581 2026-12-23T20:23:28Z Cubbi 4266 store_
```
→ 我的 344B ex27 已不在现页；现页 example 是 Cubbi 的 `peak_queue_depth` + `std::jthread` 8 个 worker 的版本（4902B 整页；example 有真实并发、输出 `peak queue depth: 44`）。

**我的建议：不覆盖 Cubbi 版**（同 12-28 fetch_max/fetch_min 裁决 ① 的先例），
把 5W1H 报告对我们 ex27 的 F5 批评（无对照/可空转）改为一条对**现页**的补充建议：在现有 example 之后加 Notes 小段（或不动）。
若要补，两条可选文案（需您裁决；原文均实测）：

选项 A（不动页面，只在报告里记录；我推荐——Cubbi 的例子已经体现「为什么需要原子 max」，且他自己的 comment 就是 "something that actually needs atomicity"）

选项 B（Notes 段补一句反例，不改 example）
```
===Notes===
A load-compare-store sequence ({{c|1=int cur = x.load(); if (v > cur) x.store(v);}}) is not atomic as a whole:
a larger value stored between the load and the store is lost (the store of a smaller maximum can overwrite it),
whereas {{tt|1=fetch_max}} is a single read-modify-write operation.
```
（实测：load-compare-store 交错得 `9`，fetch_max 同交错得 `100`，3/3 次一致；fetch_max_new.cpp）

若您仍要我原来的 fetch_max_new.cpp 替换现页 example（不建议），差异是：
old = Cubbi 的 peak_queue_depth example（193123）
new = fetch_max_new.cpp（确定性交错 load-compare-store 丢更新 vs fetch_max 保留 100，两段各 2 线程 + 原子 step 同步）
```
#include <atomic>
#include <iostream>
#include <thread>

int main() {
    // A naive load-compare-store is NOT atomic as a whole: a larger value
    // written between the load and the store is lost.
    std::atomic<int> best{5}, step{0};
    std::thread a([&]{
        int cur = best.load();                 // reads 5
        while (step.load() != 1) std::this_thread::yield();
        if (9 > cur) best.store(9);            // overwrites the 100 written below
    });
    std::thread b([&]{ best.store(100); step.store(1); });
    a.join(); b.join();
    std::cout << "load-compare-store: " << best.load() << " (lost the 100)\n";

    // fetch_max is one atomic read-modify-write: no window between read and write.
    std::atomic<int> best2{5}, step2{0};
    std::thread a2([&]{
        while (step2.load() != 1) std::this_thread::yield();
        best2.fetch_max(9, std::memory_order_relaxed);
    });
    std::thread b2([&]{ best2.fetch_max(100, std::memory_order_relaxed); step2.store(1); });
    a2.join(); b2.join();
    std::cout << "fetch_max         : " << best2.load() << " (kept the 100)\n";
}
```
output:
```
load-compare-store: 9 (lost the 100)
fetch_max         : 100 (kept the 100)
```
（-std=c++26 -O2 -pthread，g++16.2，连跑 3 次同；-std=c++20 报 no member named fetch_max）
