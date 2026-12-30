# 04-inplace_stop_callback — 判定: 拒绝（三方一致拒：该 C++26 特性三方均未实现）

**特性**：std::inplace_stop_callback（<stop_token>）（P2300R10，C++26）
**为什么引入**：与 inplace_stop_token 配套的内联回调注册对象（对象内直接存 CallbackFn，无堆分配）。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/stopcallback.inplace.general.html; /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stop_token.html
**规范**：P2300R10 / /mnt/sda3/diabloforum/cxx-2026-12-02/

## 实测（-std=c++26 -O0，三方差矩阵见 result.txt）
- **case.cpp**：典型用法用例（见同目录 case.cpp 顶部注释的规范定位）。
- **三方全部 cc=1**：gcc 16.2.0 / clang 23.1.7（brief 指定：-isystem gcc16 libstdc++ headers）/ ftlc 0.5.5 均拒绝：gcc/clang "'inplace_stop_source' is not a member of 'std'"（用例先构造 inplace_stop_source）; ftlc 'use of undeclared identifier inplace_stop_source'
- clang23 + libstdc++11 头（次要参照）同样 cc=1。
- 没有运行（无可执行文件）。
- **判定依据**：三方对同一个合法 C++26 名称给出相同的"未声明"错误 → 不是 ftlc 单方缺失，不能记 DIFF。
  三家标准库（libstdc++ 16.2 / libstdc++ 11 / ftlc 内嵌 prelude）都没有实现该特性；FTM 探针
  （__cpp_lib_senders / __cpp_lib_rcu / __cpp_lib_hazard_pointer）三家也都没有定义。

**判定：拒绝**（三方一致未实现；非 ftlc 缺陷，无 issue）
