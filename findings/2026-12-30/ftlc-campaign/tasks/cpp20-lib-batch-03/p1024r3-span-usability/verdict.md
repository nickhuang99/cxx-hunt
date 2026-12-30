# p1024r3-span-usability — Usability enhancements for std::span (P1024R3)

**判定：支持**

- **规范**：cppreference `container/span/span.html`（构造函数 (1)-(10)）；ISO `[span.cons]`/`[span.sub]`；P1024R3。
- **为什么引入**：让 span 从数组/C 数组/iter+count 构造更直观、加入因 extent 推导产生的显式性约束（explicit(extent != dynamic_extent)）并把 `first/last/subspan` 做得更易用。
- **正例**：case.cpp：`span<int,5> s = arr`（数组引用定长 extent）、`span(arr, arr+5)`、`span(arr, 4)`、`first/last/subspan`、constexpr subspan `static_assert(cf0==10 && cf.size()==2)`、`span<const int> sc = s2`；三方 cc=0 run_rc=0，stdout md5 cb709b49ff35acf6b83a425bef8cd227 一致（`ext=5 s2=5 s3=4 first=2 last=5 sub=2,3 sc=5`）。
- **边界/负例**：`span<int,5>` 与 `span<int>` 的默认构造探测：`is_default_constructible_v<span<int>>=1`，`<span<int,5>>=0`（P1024R3 去掉了默认构造，C++26 才恢复），三方一致（沙盒 p3 探针）。
- **FTM**：`__cpp_lib_span` 三方同为 202002L。
- **结论**：支持。
