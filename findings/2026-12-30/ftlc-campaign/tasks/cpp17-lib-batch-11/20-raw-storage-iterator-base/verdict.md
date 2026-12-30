# 20-raw-storage-iterator-base — DIFF

**Feature**: std::raw_storage_iterator::base
**Paper**: N4169? no — raw_storage_iterator is C++98; base() added C++17 (P0040R3? no: LWG 939 / N4190 deprecation; base() since C++17 [depr.memory.raw.storage])

## 为什么引入（why）
引入动机：raw_storage_iterator（C++17 弃用、C++20 移除）在 C++17 增加 base() 访问底层迭代器（[depr.raw.storage.iterator] / cppreference base (since C++17)）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw_storage_iterator/base.html ；/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw_storage_iterator.html

## 穿透性用例
case.cpp：raw_storage_iterator<int*,int> 构造、base()==buf、写入并 ++、base()==buf+1、两元素值；probe_raw_storage_min.cpp：最小 3 行复现。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
gcc 16.2.0 cc=0 run=0（含 -Wdeprecated-declarations 警告）输出 `base_before=1\nbase_after=1 vals=5 6` md5 c5c846ec9ffb；clang 23.1.7 同；ftlc 0.5.5 cc=1 `error: use of undeclared identifier 'raw_storage_iterator'`（probe 同）→ DIFF：C++17 标准仍保留（deprecated）该类型，ftlc 的 <memory> 完全没有它（源树 grep 0 命中），缺实现。

**Verdict: DIFF**
