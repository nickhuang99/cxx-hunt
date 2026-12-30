# 16-atomic_flag_member_notify_all_volatile — atomic_flag::notify_all / notify_all (member, +volatile overload probe)

**判定：支持**（正例三方一致；volatile 成员重载探针 ftlc 接受 vs gcc/clang 拒 —— libstdc++ 实现缺口非 ftlc bug）

- **feature**：atomic_flag::notify_all · **paper**：P1135R6 · **cxx std**：C++20 · **page**：atomic/atomic_flag/notify_all
- **规范**：ISO 草案 [atomics.flag]：`void notify_all() volatile noexcept; constexpr void notify_all() noexcept;`；cppreference `cpp/atomic/atomic_flag/notify_all.html`。
- **用例**：
  - `case.cpp`：两等待线程 f.wait(true)，clear + f.notify_all → woke=2；无等待者 notify 无操作。三方 cc=0 同输出 md5 f3eeeaa6a5336e091baae2fb1e9afe51：`woke=2|noop_ok=1|`
  - `probe_volatile_member_overload.cpp`：`vf.notify_all()`（volatile）→ ftlc cc=0 接受（标准签名）；gcc/clang cc=1（libstdc++ 16.2.0 `bits/atomic_base.h:275` 缺 volatile 重载，注释 TODO）。
- **判定说明**：与 15 同 — ftlc 符合 [atomics.flag]，gcc/clang 拒是其 host 头缺口；记 note，不报 ftlc DIFF。
- **FTM**：`__cpp_lib_atomic_wait` = 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
