# p0722r3-destroying-delete — 判定: 支持

**feature**: Destroying operator delete (FTM)*
**paper**: P0722R3

**特性**：P0722R3「Destroying operator delete」（C++20；FTM `__cpp_impl_destroying_delete` 201806L）。**为什么引入**：允许类定义 `operator delete(T*, std::destroying_delete_t)`，由释放函数自行调用析构（cppreference `language/delete.html`）。

**case.cpp**：带 destroying delete 的类，delete 后析构计数=1、hook 被调用=1，并检查 `__cpp_impl_destroying_delete` — 三方 cc=0 run=0，输出 `42 1 1 201806`（md5 60100290370b969c4a5e39bca126df96）一致。

**判定：支持**。
