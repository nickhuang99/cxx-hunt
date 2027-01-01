# 第二十五批候选（b25）——矩阵未过，不报 PM、不提交

试写的 8 例（spanstream / mdspan / coroutine_handle / streambuf）在 8 编译器矩阵上大面积 FAIL，按既定门槛（8 家全 ok 才报候选）**不提交**：

- `-std=c++23`：`<mdspan>` 5 例只有 gcc16 过（gcc11/gcc12/clang13–17 全 FAIL）；`<spanstream>` 例 gcc11/clang13–16 FAIL（仅 gcc12/gcc16/clang17 ok）。
- `-std=c++20`：`<coroutine>` 例 clang13 FAIL（clang-13 无 `__cpp_impl_coroutine`，`/usr/lib/gcc/.../c++/12/coroutine` 要求 `-fcoroutines`，而 clang-13 不认该 flag）；gcc11 的 `std::hash<coroutine_handle<>>` FAIL。
- `ex02_basic_streambuf`：`gptr()/eback()/pbase()` 是 protected，main 里不能调（8 家全 FAIL）—— 若要写需在派生类里暴露。
- `ex03_basic_filebuf_overflow`：8 家全 ok（gcc11/gcc12/gcc16 + clang13–17）—— 唯一可用的一个。

结论：这批先搁置；下一批改挑 C++20/全 8 家能过的页面（如 `cpp/io/basic_streambuf/basic_streambuf`、`cpp/memory/allocation_result` 等先跑矩阵再决定）。
