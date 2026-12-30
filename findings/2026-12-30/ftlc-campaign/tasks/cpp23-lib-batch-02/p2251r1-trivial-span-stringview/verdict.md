# p2251r1-trivial-span-stringview — span/string_view are TriviallyCopyable (P2251R1)

**判定：支持**

- **规范**：cppreference `container/span.html`, `string/basic_string_view.html`；P2251R1。
- **为什么引入**：保证 span/string_view 可 memcpy（可平凡复制），便于 ABI 与底层传递。
- **正例**：case.cpp：is_trivially_copyable/is_trivially_destructible static_assert + memcpy 复制后 data 指针/长度一致；三方 cc=0 run_rc=0 md5 264070523231a43a3efeff2a910c29b7 一致（'span=1 3 sv=b 3'）。
- **边界/负例**：无运行负例；属性本身用 static_assert 验证。
- **FTM**：无 FTM 宏；三方 static_assert 全过。
- **结论**：支持 — 正例三方一致（属性型特性以 static_assert 为证）。
