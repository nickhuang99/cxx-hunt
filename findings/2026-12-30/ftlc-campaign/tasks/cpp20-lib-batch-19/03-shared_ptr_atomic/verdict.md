# 03-shared_ptr_atomic — std::atomic<std::shared_ptr<T>>

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/shared_ptr/atomic2.html`（`template<class T> struct atomic<shared_ptr<T>>;` since C++20）；规范：ISO C++20 [util.smartptr.atomic.shared]；提案 P0718R2
- **为什么引入**：给 `shared_ptr` 一个真正的原子智能指针：避免「读/写共享控制块」要手写自旋锁（此前只有 `std::atomic_load(&p)` 自由函数，标准不保证其 wait-free；C++20 起用 `atomic<shared_ptr<T>>` 取代那些自由函数），支持 load/store/exchange/compare_exchange_weak/strong 与内存序。
- **用例**（`case.cpp`）：`store`、`load`、`exchange`、`compare_exchange_strong`（成功换新值）、`is_always_lock_free`、`__cpp_lib_atomic_shared_ptr=201711L`（三方同）、另起 `std::thread` 跨线程 `store` 后 join 读回 `8`。
- **实测**：case.cpp 三方 cc=0 run=0 md5 747512649f49f6f0d024ddf5746367df 一致（`q=1 old=1 ok=1 now=3 use=3,3|lockfree=0|ftm=201711|thread=8|`）。
- **备注**：`use=3,3` 反映 `q` 与 `old` 同控制块时的引用计数（`now` 已换到新控制块），三方一致。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
