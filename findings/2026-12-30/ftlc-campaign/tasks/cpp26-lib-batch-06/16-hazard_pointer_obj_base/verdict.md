# 16-hazard_pointer_obj_base — 判定: 拒绝（三方一致拒：`<hazard_pointer>` 三家标准库都未提供）

**特性**：std::hazard_pointer_obj_base（`<hazard_pointer>`）（P2530R3，C++26）
**为什么引入**：Hazard Pointer 保护对象的基类，继承后 retire() 安全延迟回收。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/saferecl.hp.base.html; /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/hazard_pointer.html
**规范**：ISO C++26 P2530R3 / /mnt/sda3/diabloforum/cxx-2026-12-02/（rcu.syn.html / saferecl.rcu.*.html / hazard.pointer.syn.html / saferecl.hp.*.html）

## 实测（-std=c++26 -O0，三方差矩阵见 result.txt）
- **case.cpp**：按规范 synopsis 写的典型用例（顶部注释给规范定位）。
- **三方全部 cc=1，且都是头文件不存在**：gcc 16.2.0 `fatal error: hazard_pointer: No such file or directory`；clang 23.1.7 `'hazard_pointer' file not found`；ftlc 0.5.5 `'hazard_pointer' file not found`。
- clang23 + libstdc++11 头（次要参照）同样 `'hazard_pointer' file not found`。
- 无运行（无可执行文件）。
- **判定依据**：三家标准库均无该头 → 三方一致拒绝，不是 ftlc 单方缺失 → 不是 DIFF，无 issue。
  FTM 探针：三家都没有 __cpp_lib_rcu / __cpp_lib_hazard_pointer。
  结论与 cpp26-lib-batch-01 的 07/08（`<rcu>`/`<hazard_pointer>` FTM 行，同样 拒绝）一致。

**判定：拒绝**（三方一致未实现；非 ftlc 缺陷，无 issue）
