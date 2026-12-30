# 08-stoppable-source — 判定: 支持（exposition-only 概念，三方按 [stoptoken.concepts] 定义行为一致）

**特性**：stoppable-source（[stoptoken.concepts]/8，C++26，exposition only；cppreference 无对应页）
**为什么引入**：把 stop_source 的基本接口（get_token() -> stoppable_token、stop_possible/stop_requested noexcept bool、request_stop() -> bool）抽象成概念，让管线和 sender 适配器可泛化任何 stop source。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/stoptoken.concepts.html；/mnt/sda3/diabloforum/cxx-2026-12-02/thread.stoptoken.syn.html
**规范**：ISO C++26 [stoptoken.concepts]（P2300R10）

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：把标准条文里的 stoppable_token / stoppable-source 两个 exposition-only 概念逐字复写成可观测概念，
  用符合/不符合的自定义模型（MySource / NoReqSrc）检验：`model=1 noreq=0 first=1 second=0 requested=1`。
- **三方 cc=0 run=0 输出逐字节一致** md5 `64790f0cea9ddfb9f05c0ae004d7419b`（gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5；clang+libstdc++11 参照同）。
- **判定依据**：该特性本身是 exposition-only（实现不可直接命名），三方对同一概念的语义（满足/不满足、request_stop 幂等）完全一致 → 支持。
- 标准库真正的 std::stop_source / std::stop_token 在 C++20 语义下的同一观测见 19-stoppable-source-alt。

**判定：支持**
