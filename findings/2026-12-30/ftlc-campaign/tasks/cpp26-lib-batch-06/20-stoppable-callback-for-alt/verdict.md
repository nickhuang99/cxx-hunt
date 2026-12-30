# 20-stoppable-callback-for-alt — 判定: 支持（exposition-only 概念，用户模型三方一致）

**特性**：stoppable-callback-for（[stoptoken.concepts]/1，C++26，exposition only）
**为什么引入**：判定"给定 CallbackFn 与 Token 能否构造其停止回调对象"（invocable + constructible_from<CallbackFn, Initializer> + 存在 stop_callback_for_t<Token,CallbackFn> 且能从 (const Token&, Initializer) 构造），是 [stopcallback] 各构造函数约束的基础。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/stoptoken.concepts.html；/mnt/sda3/diabloforum/cxx-2026-12-02/stopcallback.general.html
**规范**：ISO C++26 [stoptoken.concepts]/1

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：逐字复写该 exposition-only 概念 + 用户 Token 模型（MyTok::callback_type<F> = MyHolder<F>）：
  正例 `pos=1`；反例：非 invocable（`int`）`0`、不可从 int 构造的初始化器 `0`、无 callback_type 的 Token `0`；正例实际触发回调 `hits=1`。
- **三方 cc=0 run=0 输出逐字节一致** md5 `5891ca6073273f79247b3d4e9960309e`（gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5）。
- 与 09-stoppable-callback-for 的区别：09 用真实 std::stop_callback<void(*)()> 的构造函数约束探测，暴露了 ftlc
  对 capture-default lambda 的误判（DIFF）；本目录的纯概念/用户模型三方一致 → 支持。

**判定：支持**
