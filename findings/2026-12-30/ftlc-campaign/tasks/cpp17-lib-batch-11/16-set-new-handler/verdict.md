# 16-set-new-handler — 支持

**Feature**: std::set_new_handler / std::get_new_handler
**Paper**: C++98 (set_new_handler) + N4259/P0006R0 (get_new_handler, C++11)

## 为什么引入（why）
引入动机：分配函数失败时调用全局 new_handler，用户可安装（释放备用内存/抛 bad_alloc）[new.handler]/[new.delete]。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/set_new_handler.html ；/mnt/sda3/diabloforum/cxx-2026-12-02/set.new.handler.html ；get.new.handler.html ；new.handler.html

## 穿透性用例
case.cpp：初始为 null、set 返回旧值、get 回读新 handler、超大分配触发 handler 并在 handler 中抛 bad_alloc、set_new_handler(nullptr) 归还旧值、数组 new[] 同样触发、new_handler 类型断言、set/get noexcept。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）
三方 cc=0 run=0 md5 a5a2b5707926 相同。

**Verdict: 支持**
