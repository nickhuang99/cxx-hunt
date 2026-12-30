# 04-weak_ptr_atomic — std::atomic<std::weak_ptr<T>>

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/weak_ptr/atomic2.html`（`template<class T> struct atomic<weak_ptr<T>>;` since C++20）；规范：ISO C++20 [util.smartptr.atomic.weak]；提案 P0718R2
- **为什么引入**：与 `atomic<shared_ptr>` 配套：让 `weak_ptr` 可原子地读写、交换、比较交换；主要用途是跨线程发布/取消观察者而不增加强引用计数。
- **用例**（`case.cpp`）：`store(p)`、`load().lock()` 得 `11`、`exchange` 后 `now=12`、`compare_exchange_strong` ok、再 `reset` 强引用后 `expired=0/use=1`（原子对象里仍持一个 weak 引用，控制块存活）。
- **实测**：case.cpp 三方 cc=0 run=0 md5 721582765e9784840322414277c5893d 一致（`l=11 ok=1 now=12 old_lock=11|lockfree=0|expired=0 use=1|`）。
- **备注**：`weak_ptr` 特化无独立 FTM（与 `__cpp_lib_atomic_shared_ptr` 同族）；三方 `is_always_lock_free=0` 一致。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
