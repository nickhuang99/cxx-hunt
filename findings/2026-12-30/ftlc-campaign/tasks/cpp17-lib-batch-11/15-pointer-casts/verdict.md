# 15-pointer-casts — DIFF

**Feature**: static_pointer_cast / dynamic_pointer_cast / const_pointer_cast / reinterpret_pointer_cast
**Paper**: P0414R2 (reinterpret_pointer_cast); LWG 2485

## 为什么引入（why）
引入动机：[util.smartptr.shared.cast] 让 shared_ptr 的类型转换共享控制块；reinterpret_pointer_cast 在 C++17 (P0414R2) 补齐，以 reinterpret_cast 语义（不做基类调整）重解释存储指针。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/pointer_cast.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/util.smartptr.shared.html

## 穿透性用例
case.cpp（正例）：static/dynamic/const/reinterpret 四件套、失败 dynamic 返回空、空源返回空、use_count 共享、owner_before 同控制块、noexcept 与返回类型断言；三个最小探针：probe_rvalue.cpp / probe_const_cast.cpp / probe_mi_reinterpret.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
case.cpp 三方 cc=0 run=0 md5 ef9206424e83 相同（正对照：C++17 const& 重载全一致）。
\ Probe 结果（均 gcc=clang 与 ftlc 分叉 → DIFF）：
  - probe_rvalue.cpp: `std::static_pointer_cast<B>(std::move(d))` under -std=c++17。gcc/clang cc=0 run=0 输出 `b=1 d_empty=0`（按 const& 重载，d 不被移空）；ftlc cc=0 run=1 输出 `b=1 d_empty=1` —— ftlc 无条件声明了 C++20 的 rvalue 重载并真的移空源（-std=c++20 下三方一致）。lded 同类 `dynamic_pointer_cast<B>(std::move(d))` 亦同。
  - probe_const_cast.cpp: `const_pointer_cast<D>(shared_ptr<B>)`（B 是多态基类、D 派生，`const_cast<D*>(B*)` ill-formed）：gcc=clang cc=1 拒；ftlc cc=0 接受（memory.hpp:820 `const_pointer_cast` 直接转发 static_pointer_cast，不检查 const_cast 良构性，[util.smartptr.shared.cast]/5,6）。
  - probe_mi_reinterpret.cpp: 多重继承 reinterpret_pointer_cast 指针被调整 → known #993 item 4（ftlc same_ptr=0 vs gcc/clang 1），不重复报。

**Verdict: DIFF**
