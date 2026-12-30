# 14-p3323r1-cv-atomic — 判定: DIFF

**特性**：P3323R1 (DR11/20) cv-qualified types in std::atomic and std::atomic_ref（C++26）
**为什么引入**：允许 atomic_ref<const T>/atomic_ref<volatile T>（value_type=remove_cv_t<T>，address 返回 COPYCV）；atomic<const T> 依旧 ill-formed。
**规范 / 文档**：cppreference local: en/cpp/atomic/atomic_ref.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/atomics.ref.generic.general.html（`using value_type = remove_cv_t<T>;`）、atomics.types.generic.general.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`atomic_ref<const int> r(const_cast<int&>(c))` + static_assert `value_type==int`、`atomic_ref<volatile int>::value_type==int`。**gcc cc=0 输出 `7 1`（md5 03c0cdc850e4e7152c44d0defab867ce）；clangctl(gcc16 headers) cc=0 同 md5**；ftlc cc=1 `static assertion failed`（ftlc 的 atomic_ref<const int>::value_type 是 const int，不是 int）。
- **min/atomic_const.cpp**：`std::atomic<const int> a;` → **gcc cc=1（`static assertion failed: template argument for std::atomic must not be const or volatile`）、clang/clangctl cc=1；ftlc cc=0**（接受 ill-formed 程序，运行 rc=0 空输出）。
- **判定依据**：gcc=clangclt 一致；ftlc (a) 拒了合法的 atomic_ref<const T>（value_type 错），(b) 收了非法 atomic<const int> → DIFF 候选（查重「std::atomic<const」3 命中 #328/#1274/… 全无关；P3323R1 未报）。

**判定：DIFF**
