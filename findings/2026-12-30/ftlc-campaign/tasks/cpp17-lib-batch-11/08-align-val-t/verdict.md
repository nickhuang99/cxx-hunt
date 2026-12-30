# 08-align-val-t — 支持

**Feature**: std::align_val_t
**Paper**: P0035R4 (Dynamic memory allocation for over-aligned data)

## 为什么引入（why）
引入动机：让 over-aligned 类型的 new 调用带去对齐参数的 operator new(size_t, align_val_t)（否则 alignas(64) 会静默错对齐）（[new.delete]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/align_val_t.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/new.syn.html

## 穿透性用例（case.cpp）
case.cpp：枚举/底层 size_t/显式转换断言、|__cpp_aligned_new|=201606L、替换 align_val_t 版 operator new/delete 后 alignas(64)/alignas(128) 单对象与数组均走对齐重载且地址真对齐、普通 int new 不走该重载、直接调用 ::operator new(16, align_val_t{32})。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 3691f0390a9c 相同。

**Verdict: 支持** — 三方编译/运行/输出完全一致。
