# p0627r6-unreachable — std::unreachable() (P0627R6)

**判定：支持**

- **规范**：cppreference `utility/unreachable.html`；P0627R6。
- **为什么引入**：告诉优化器与读者该点不可达，替代 UB 注释或 __builtin_unreachable。
- **正例**：case.cpp：if/switch 的 default 分支调用 std::unreachable()，只走可达分支；三方 cc=0 run_rc=0 md5 3d530d2374fc82e303ab01479c999e46 一致（'f=1,0 g=10,20'）。
- **边界/负例**：std::unreachable() 本身是 UB（不可达处执行即 UB），不适合写可运行负例；用可达路径验证声明可用。
- **FTM**：`__cpp_lib_unreachable` = 202202L 三方一致。
- **结论**：支持 — 正例三方一致；FTM 一致。
