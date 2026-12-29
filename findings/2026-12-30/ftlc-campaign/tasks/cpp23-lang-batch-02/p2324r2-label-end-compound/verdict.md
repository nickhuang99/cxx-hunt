# p2324r2-label-end-compound — 支持

**判定：支持**

- **规范**：P2324R2（Labels at the end of compound statements）；cppreference `language/statements.html`（label 需跟一条 statement；C++23 前复合语句末尾不能直接跟标签）。
- **为什么引入**：C23 / C 允许 `{ ... done: }`，C++ 以前要求标签后必须有语句（得写 `done: ;`）；P2324R2 允许标签出现在复合语句末尾（隐式空语句）。
- **用例**：`case.cpp`：`void v(int x){ ... done: }`（void 返回 + goto 到末尾标签）、`int g(int x){ switch(x){ case 0: goto out; default: x++; out: } ... }`；`int f` 在标签处无 return 的情形不再作主用例（三方有 warning 差异，改 void）。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
- **注意**：初版把 `int f(int x){ if(x) goto done; x=7; done: }` 写成返回 int 的函数，三方编译通过但**运行都触发 SIGILL(132)**（无 return 语句的未定义行为）；已改为返回 void 的 `v`，三方干净 rc=0。
- **判定：支持**（三方一致）。
