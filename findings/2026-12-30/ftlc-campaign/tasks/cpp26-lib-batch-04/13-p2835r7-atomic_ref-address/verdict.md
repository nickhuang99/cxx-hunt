# 13-p2835r7-atomic_ref-address — 判定: DIFF

**特性**：P2835R7 std::atomic_ref::address()（C++26）
**为什么引入**：`address()` 返回 atomic_ref 引用的地址（address-return-type = COPYCV(T,void)*），用于传给低层 intrinsic / 检查同一对象。
**规范 / 文档**：cppreference local: en/cpp/atomic/atomic_ref.html（`atomic_ref::address (C++26)`）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/atomics.ref.generic.general.html（`address-return-type address() const noexcept;`）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`int x=0; atomic_ref<int> r(x); void* p = r.address(); *(int*)p = 5;` → **gcc cc=0 run 输出 `1 5 1`（md5 2b5aa27d53cc3fc666c47e7ba5b63aac）**；clangctl(gcc16 headers) cc=0 同 md5。
- **ftlc cc=1**：`error: no member function named 'address' in 'std::atomic_ref<int>'`（min 同）；ftlc threads.hpp atomic_ref 无 address()。
- **FTM**：`__cpp_lib_atomic_ref` ftlc=201806L、gcc=202603L（#701 家族）；但此处是缺成员函数（语义缺失），非仅宏。
- **判定依据**：gcc(=clangctl) 接受、ftlc 拒绝 → DIFF 候选（查重 `atomic_ref address` total=0）。

**判定：DIFF**
