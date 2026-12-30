# p2401r0-exchange-noexcept — conditional noexcept on std::exchange (P2401R0)

**判定：支持**

- **规范**：cppreference `utility/exchange.html`；P2401R0。
- **为什么引入**：std::exchange 的异常规格随类型条件化，泛型代码里 noexcept 传播才正确。
- **正例**：case.cpp：noexcept 对 noexcept 移动类 / 非 noexcept 移动类 / int 的条件 static_assert + 运行输出；三方 cc=0 run_rc=0 md5 7618eb09d3c2f82cba21973191f7f12f 一致（'xchg=1,9 noexcept_A=1 noexcept_NN=0'）。
- **边界/负例**：NotNothrow 负例（!noexcept 成立）三方一致。
- **FTM**：无 FTM 宏（libstdc++/clang 也未定义）。
- **结论**：支持 — 正例三方一致。
