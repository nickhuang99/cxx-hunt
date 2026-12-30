# 06-stoppable_token — 判定: 拒绝（三方一致拒：该 C++26 特性三方均未实现）

**特性**：std::stoppable_token（<stop_token> concept）（P2300R10，C++26）
**为什么引入**：C++26 把 stop token 的基本接口抽象成 stoppable_token 概念（callback_type 别名 + stop_requested/stop_possible noexcept + copyable + equality_comparable），泛化 stop 回调。
**本地文档**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/stoppable_token.html; /mnt/sda3/diabloforum/cxx-2026-12-02/stoptoken.concepts.html
**规范**：P2300R10 / /mnt/sda3/diabloforum/cxx-2026-12-02/

## 实测（-std=c++26 -O0，三方差矩阵见 result.txt）
- **case.cpp**：典型用法用例（见同目录 case.cpp 顶部注释的规范定位）。
- **三方全部 cc=1**：gcc 16.2.0 / clang 23.1.7（brief 指定：-isystem gcc16 libstdc++ headers）/ ftlc 0.5.5 均拒绝：gcc/clang "'stoppable_token' is not a member of 'std'"; ftlc 'use of undeclared identifier stoppable_token'
- clang23 + libstdc++11 头（次要参照）同样 cc=1。
- 没有运行（无可执行文件）。
- **判定依据**：三方对同一个合法 C++26 名称给出相同的"未声明"错误 → 不是 ftlc 单方缺失，不能记 DIFF。
  三家标准库（libstdc++ 16.2 / libstdc++ 11 / ftlc 内嵌 prelude）都没有实现该特性；FTM 探针
  （__cpp_lib_senders / __cpp_lib_rcu / __cpp_lib_hazard_pointer）三家也都没有定义。

**判定：拒绝**（三方一致未实现；非 ftlc 缺陷，无 issue）
