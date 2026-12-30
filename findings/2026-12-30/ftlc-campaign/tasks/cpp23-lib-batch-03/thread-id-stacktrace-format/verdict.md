# thread-id-stacktrace-format — 判定: DIFF

**特性**：P2693R1 | formatter<std::thread::id> and formatter<std::basic_stacktrace>。**paper**：P2693R1。
**为什么引入 / 规范**：read: cppreference cpp/thread/thread/id/formatter + cpp/utility/basic_stacktrace; why: std::format support for thread::id and stacktrace. case.cpp (thread::id format==ostream output) 3-way cc=0 md5 67ae6451c7920372d455bf0d86ea76fa (numeric value differs: ftlc 7-digit id vs gcc pthread_t — unspecified, ostream==format in each compiler). DIFF: formatting std::basic_stacktrace (and stacktrace_entry) fails to COMPILE in ftlc: `error: incomplete type 'std::tuple_size<std::stacktrace_entry>'` (instantiated from formatter<stacktrace_entry>::format); gcc 16.2.0 and clang 23.1.7 `-c` cc=0 and link with -lstdc++exp cc=0, run format prints stack frames. repro_stacktrace_fmt.cpp; refs [format.formatter.spec] formatter<basic_stacktrace> added by P2693R1; related-but-different known #1239 (stacktrace current() empty stub).

**case.cpp**：thread-id-stacktrace-format/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 67ae6451c7920372d455bf0d86ea76fa |
| clang 23.1.7 | 0 | 0 | 67ae6451c7920372d455bf0d86ea76fa |
| ftlc 0.5.5 | 0 | 0 | 67ae6451c7920372d455bf0d86ea76fa |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：DIFF**
