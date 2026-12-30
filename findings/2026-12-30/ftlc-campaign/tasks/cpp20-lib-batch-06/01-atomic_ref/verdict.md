# 01-atomic_ref — std::atomic_ref (FTM)*

**判定：DIFF**（正例 case.cpp 三方一致；反例 repro_min.cpp / probe_neg_atomic_ref_ref.cpp：ftlc 接受非法类型，gcc=clang 拒 → 新 issue 候选，见 issue-draft.md）

- **feature**：std::atomic_ref · **paper**：P0019R8 · **cxx std**：C++20 · **page**：atomic/atomic_ref
- **规范**：cppreference 本地 `cpp/atomic/atomic_ref.html` + `atomic_ref/*.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/atomics.ref.generic.html` [atomics.ref.generic.general]/2；本地 cppreference 无 P 提案 PDF。
- **为什么引入**：让已有的非原子对象（成员/数组元素）也能做原子操作，无需把对象包进 std::atomic；P0019R8 提供 required_alignment / fetch_add / exchange / compare_exchange / wait / notify_one / notify_all。
- **用例**：`case.cpp` — 穿透性：alignas(required_alignment) int；fetch_add(5) 返回旧值 10；exchange(30) 返回 15；compare_exchange_strong(30→99)；store(100)；is_lock_free / is_always_lock_free / required_alignment%alignof(int)==0；C++20 成员 wait(99)/notify_one/notify_all（值不等立即返回）。
- **实测**：正例 case.cpp — gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc=0 三方同输出 md5 d3f021effb264a42b610e2de53f7acd8：`old=10 prev=15 cas=1 ld=100 v=100|aligned=1 lf=1 always=1|wait_imm=1|`；反例 repro_min.cpp — gcc_cc=1 clang_cc=1 **ftlc_cc=0**（ftlc 运行 rc=0）。
- **反例探针（DIFF，见 issue-draft.md）**：
  - `probe_neg_atomic_ref_nontrivial.cpp`：`NC`（用户提供 ctor）配 `std::atomic_ref<NC>` — 标准 [atomics.ref.generic.general]/2「The program is ill-formed if is_trivially_copyable_v<T> is false」→ gcc 16.2.0 / clang 23.1.7 cc=1（libstdc++ static_assert），**ftlc cc=0**（接受并运行 rc=0）。
  - `probe_neg_atomic_ref_ref.cpp`：`std::atomic_ref<int&>` → gcc/clang cc=1（incomplete type），**ftlc cc=0**。
  - 关联：#1244 是 std::atomic<T> 的非 trivially-copyable 接受（C++11 头），"atomic_ref 对非 trivially-copyable / 引用类型也接受"的查重 0 命中（见 dedup-search.txt）；issue-draft.md 记为新候选（建议与 #1244 同族）。
- **FTM**：`__cpp_lib_atomic_ref` = 201806L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
