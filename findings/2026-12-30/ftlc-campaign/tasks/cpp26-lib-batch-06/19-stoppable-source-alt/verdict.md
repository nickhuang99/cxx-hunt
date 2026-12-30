# 19-stoppable-source-alt — 判定: 支持（std::stop_source 满足 stoppable-source 核心要求，语义三方一致）

**特性**：stoppable-source 的库侧观测（std::stop_source / std::stop_token，C++26 [stoptoken.concepts]/8 的模型要求）
**为什么引入**：stoppable-source 概念的语义要求（disengaged stop source 的 get_token 返回 disengaged token、
stop_possible() 在未请求且无关联 source 时为 false、request_stop() 只在首次返回 true、stop_requested 同步）必须对标准库 std::stop_source 成立。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/stoptoken.concepts.html；/mnt/sda3/diabloforum/cxx-2026-12-02/stopsource.general.html；/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/stop_source.html
**规范**：ISO C++26 [stoptoken.concepts]/8-12 / [stopsource]

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：在标准 std::stop_source/std::stop_token 上检验可观测的概念条件（copyable、equality_comparable
  noexcept stop_requested/stop_possible、get_token 返回 stoppable_token、request_stop 幂等，首次 true 再次 false，stop_requested 置位）。
  输出 `concept=1 token_iface=1 before_possible=1 first=1 second=0 requested=1`。
- **三方 cc=0 run=0 输出逐字节一致** md5 `bc5267b69e9f285c4ceb5926d140b51d`（gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）。
- 注：C++26 新增的 `std::stop_token::callback_type` 成员别名三家标准库都还没有（见 06 及 probe），
  所以本观测不用它——只观测 [stoptoken.concepts] 中 C++20 就存在的部分。

**判定：支持**
