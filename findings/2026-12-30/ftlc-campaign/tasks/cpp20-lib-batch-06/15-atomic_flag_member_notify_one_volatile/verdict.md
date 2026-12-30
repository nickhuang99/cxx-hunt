# 15-atomic_flag_member_notify_one_volatile — atomic_flag::notify_one / notify_one (member, +volatile overload probe)

**判定：支持**（正例三方一致；volatile 成员重载探针 ftlc 接受 vs gcc/clang 拒 —— libstdc++ 实现缺口非 ftlc bug）

- **feature**：atomic_flag::notify_one · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag/notify_one
- **规范**：ISO 草案 [atomics.flag]：`void notify_one() volatile noexcept; constexpr void notify_one() noexcept;`；cppreference `cpp/atomic/atomic_flag/notify_one.html`。
- **为什么引入**：volatile 限定对象上的 notify_one 重载（标准要求）。
- **用例**：
  - `case.cpp`：正常成员 notify_one 语义（两等待线程，notify_one 后至少一个醒来 → after_one_ge1=1，notify_all 收尾 → 2）。三方 cc=0 同输出 md5 4b1da8d6793d66c0d62fb260807d2ccf。
  - `probe_volatile_member_overload.cpp`：`volatile std::atomic_flag& vf` 上 `vf.notify_one()` → ftlc cc=0（按标准签名接受）；gcc 16.2.0 / clang 23.1.7 cc=1（libstdc++ 16.2.0 `bits/atomic_base.h:269` 仅有非 volatile 的 `notify_one() noexcept`，源码注释 "TODO add const volatile overload"）。
- **判定说明**：标准 [atomics.flag] 明确有 `volatile` 重载，ftlc 的接受是符合标准的；gcc/clang 的拒绝来自其 host libstdc++ 头缺口。**不算 ftlc DIFF**，记 note。
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
