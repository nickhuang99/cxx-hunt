# p2741r3-static-assert-messages — P2741R3 User-generated static_assert messages (FTM)*

**判定：DIFF**

- **规范依据**：P2741R3（C++26）；ISO 草案 [dcl.dcl]/static.assert；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/static_assert.html`、`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`（__cpp_static_assert 202306L）
- **为什么引入**：让 static_assert 的消息可以是程序生成的对象（有 constexpr data()/size()），而不必是字面字符串。
- **正例** `case.cpp`：字面量消息与 P2741R3 消息对象 `Msg{}`（constexpr data()/size()）三方 cc=0、run_rc=0、stdout `1`（md5 `b026324c6904b2a9cb4b88d6d61c81d1`）一致；`probe_failing_msg.cpp`：失败的 `static_assert(false, Msg{})` 三方都报错 `error: static assertion failed: oops`（cc=1）。
- **反例（DIFF）** `neg_pointer_message.cpp` / `min.cpp`：`constexpr const char* m = "msg"; static_assert(1==1, m);`——消息必须是字符串字面量或含 data()/size() 的对象，普通指针不行。
  gcc 16.2：`error: request for member 'size' in 'm', which is of non-class type 'const char* const'`（cc=1）；clang 23.1.7：`error: the message in a static assertion must be a string literal or an object with 'data()' and 'size()' member functions`（cc=1）；**ftlc 0.5.5 cc=0**。
- **已知关联**：#361（closed）"C++26: the text of a `static_assert` message object (P2741) is not shown"——不同问题（消息显示），查重命中 #361；本条为「非字面量/非对象消息未诊断」。
- **FTM**：ftlc `__cpp_static_assert=201411L`（应 202306L），属 #701。
- **结论**：正例=支持，ftlc 不校验消息表达式形态 → **DIFF（候选 bug）**。
- **FTM**：__cpp_static_assert: ftlc=201411L（gcc/clang=202306L）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
