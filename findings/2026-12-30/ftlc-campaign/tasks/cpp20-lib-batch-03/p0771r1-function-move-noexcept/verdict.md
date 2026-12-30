# p0771r1-function-move-noexcept — std::function's move constructor should be noexcept (P0771R1)

**判定：支持**

- **规范**：cppreference `utility/functional/function/function.html`；ISO `[func.wrap.func]`；P0771R1（DR against C++11/14/17，C++20 起）。
- **为什么引入**：std::function 移动构造不能抛（只转移内部指针/缓冲区），标记 noexcept 让容器 reallocate/swap 走不抛异常路径。
- **正例**：case.cpp：`static_assert(is_nothrow_move_constructible_v<std::function<void()>>)` 与 `<int(int)>`；构造大状态 callable（Payload 带 64B pad，堆分配路径）与函数指针（小对象路径）后 move，验证源为空、目标可调；三方 cc=0 run_rc=0，md5 e1152906af7ddf95f1a6caa59844cbc5 一致（`r1=11 r2=12 moved_from_has=0 r3=8 i=10`）。
- **边界/负例**：move 后 moved-from 状态 bool 为 false（noexcept 路径下不抛）。
- **FTM**：P0771R1 无独立 feature-test macro。
- **结论**：支持。
