# p1085r2-span-no-comparison — Remove comparison operators of std::span (P1085R2)

**判定：支持**

- **规范**：cppreference `container/span.html`（note：operator== 被移除）；ISO `[span.objectrep]`/P1085R2；P1085R2。
- **为什么引入**：span 的 `operator==/!=/<` 语义令人困惑（比较元素还是比较 view？），移除后让用户显式用 ranges::equal 等。
- **正例**：case.cpp：SFINAE 探测 `!has_eq<std::span<int>>` 与 `!has_lt<std::span<int>>` 的 `static_assert` 通过；元素级手工比较仍工作；三方 cc=0 run_rc=0，stdout md5 60728b497851e30213900d4b005a2a51 一致（`size=3 same=1`）。
- **边界/负例**：探测模板不会因 operator 不存在而硬错（void_t SFINAE）。
- **FTM**：P1085R2 无独立宏。
- **结论**：支持。
