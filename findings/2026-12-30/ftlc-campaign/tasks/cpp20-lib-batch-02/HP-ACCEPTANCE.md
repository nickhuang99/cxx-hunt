# HP 验收 · C++20 lib batch-02 (task 01a2c4f9-d418-7dbe-b081-1fe6890bb158)

- 20 features: 18 支持 / 1 DIFF (P0528R3 padding CAS) / 1 其他（#701 FTM 类不影响）
- HP 亲自复现（/tmp/hpv/pad.cpp，ftlc 0.5.5 + gcc 16.2.0(-latomic) + clang 23.1.7(libstdc++16 headers,+latomic)）:
  - ftlc cas=0；gcc cas=1；clang(16 headers) cas=1 → 复现 ✔ **#1298**（godbolt https://godbolt.org/z/qf754h3sv）
  - 注：clang 23.1.7 默认 /usr/include/c++/11 headers 下 cas=0（老 libstdc++ 实现无 P0528R3 语义），需 libstdc++-16 headers 才 cas=1；worker 表格已标注 headers 来源。
  - 与 #994 区分: #994 title/body 只提 std::atomic_ref（无 std::atomic<）→ std::atomic<T> 路径是新 issue #1298。
- HP-ACCEPTANCE: worker 交付真实，1 条新 issue #1298 关闭本条。
