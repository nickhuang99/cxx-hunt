# 01-p2075r6-philox_engine — 判定: DIFF

**特性**：P2075R6 std::philox_engine（C++26）
**为什么引入**：counter-based PRNG（Philox 4x32/4x64），可并行按 counter 定位，长周期、抗 Crush；提供 result_type/word_size/word_count/round_count 与 multipliers/round_consts。
**规范 / 文档**：cppreference local: en/cpp/numeric/random/philox_engine.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/rand.predef.html、version.syn.html（`__cpp_lib_philox_engine`）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **正例 case.cpp**：`std::philox_engine<uint_fast32_t,32,4,10,0xCD9E8D57,0x9E3779B9,0xD2511F53,0xBB67AE85>` + `std::philox4x32`；seed 42 两次得同值、discard(2)、min()/max() 断言。**gcc 16.2.0 cc=0 运行输出 `2632642643 2632642643 1463989207 1 0 4294967295`（md5 1a3308ed3707092ab11d8bce898d9688）**；clang23+libstdc++11 headers 同结果（control clangctl cc=0 同 md5）。
- **ftlc 0.5.5 cc=1**：`case.cpp:7:18: error: 'std::philox_engine' does not name a type`；min/philox4x32.cpp 同：`use of undeclared identifier 'philox4x32'`（ftlc prelude random.hpp 无 philox，grep `philox` 0 命中）。clang23 用 /usr/include/c++/11 headers 也 cc=1（`no template named 'philox_engine'`）= 旧 header 限制，不是 ftlc 差异；gcc16 headers 下 clang23 cc=0。
- **FTM**：`__cpp_lib_philox_engine` ftlc 未定义、gcc 202406L（#701 家族，不另报）。
- **判定依据**：gcc(=clang23+gcc16 headers) 接受且运行，ftlc 拒绝（缺实现）→ 候选 bug（缺 std::philox_engine，与 #937 simd 同类「C++26 库整体缺失」）。查重 GitHub `philox` total=0。

**判定：DIFF**
