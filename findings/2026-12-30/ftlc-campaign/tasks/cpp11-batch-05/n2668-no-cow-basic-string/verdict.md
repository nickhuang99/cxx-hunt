# N2668 — Disallowing COW (copy-on-write) std::basic_string

**判定：支持**

- **规范**：N2668（Concurrency Modifications to basic_string）；C++11 [string.require]；cppreference `string/basic_string.html`（C++11 起 `basic_string` 禁止 COW：拷贝独立，`data()` 以 null 结尾，修改只使被改位置及之后迭代器失效）。
- **为什么引入**：COW 字符串在多线程下 `const` 成员函数（`operator[]`/`begin()`）隐含数据竞争；C++11 明确禁止 COW，要求拷贝即可独立修改。
- **用例**：`case.cpp` —— 拷贝 `a` → `b` 后改 `b[0]='H'`，`a` 必须仍是 `hello`；`a.data() != b.data()`（非共享存储）；`data()[size()]=='\0'`（C++11 起 data() 的终止 nul 保证）。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run=0，md5 85f938542626，三方 `a=hello b=Hello` / `distinct=1` / `nullterm=1 c=abc` 逐字节一致。
- **判定：支持**。
