# 19-atomic_ctor — std::atomic<T>::atomic (C++20 value-initializing default ctor)

**判定：DIFF**（正例 case.cpp 三方一致；repro_min.cpp：ftlc 跳过非 constexpr 的 static_assert 只发 warning，gcc=clang 拒 → 已属已知家族 #410/#888/#925/#1223，batch-04 17-p0883r2 已报同条，不新开 issue）

- **feature**：atomic<T>::atomic() / atomic(T) / constexpr default ctor（value-initializes T() since C++20）· **paper**：P0883R2 + LWG 4169 · **cxx std**：C++20 · **page**：atomic/atomic/atomic
- **规范**：cppreference `cpp/atomic/atomic/atomic.html`（since C++20: `constexpr atomic() noexcept(is_nothrow_default_constructible_v<T>);` value-initializes the underlying object）；ISO 草案 [atomics.types.generic]。
- **为什么引入**：C++20 起默认构造 std::atomic 会值初始化底层对象（C++11 时未初始化需 atomic_init），且默认构造变 constexpr。
- **用例**：`case.cpp` — `std::atomic<int> a;` 默认后 a.load()==0（值初始化）；`std::atomic<int> b{42}`；constexpr `std::atomic<int> ca{}` 编译期可构造；`std::atomic_flag f;` 默认 clear；is_copy_constructible_v<atomic<int>>==0；is_nothrow_default_constructible==1。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，同输出 md5 b4e7219ed73e231446cd4e298edbdff0：`a=0 b=42 ca_runtime=0 flag=0 copyable=0|nothrow=1|`
- **探针**：
  - `probe_neg_atomic_copy.cpp`：拷贝构造 `std::atomic<int> b(a)` → 三方 cc=1 同拒（删除的拷贝构造）。
  - `probe_neg_constexpr_load_static_assert.cpp`：`constexpr std::atomic<int> ai{}; static_assert(ai.load() == 0);` — C++20 的 atomic::load 不是 constexpr → gcc/clang cc=1 拒；**ftlc cc=0**，仅 warning `static assertion not checked: FTLC cannot evaluate 'ai.load() == 0' [-Wstatic-assert-unchecked]` 并跳过断言。属 static_assert 未求值跳过家族（#410/#888/#925/#1223，batch-04 17-p0883r2 已报同一条），**不新开 issue**（issue-draft.md 记作已知家族）。
- **FTM**：`__cpp_lib_atomic_value_initialization` = 201911L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
