# p1502r1-header-units — Standard library header units (P1502R1)

**判定：ftlc-unsupported**

- **规范**：cppreference `module.html`（header units）；ISO `[module.unit]`/`[module.import]`；P1502R1。
- **为什么引入**：允许 `import <vector>;` 形式的 header unit 导入标准库头，替代 `#include`，带来模块化编译性能/命名空间隔离。
- **正例（case.cpp）**：`import <vector>; import <string>; import <iostream>;` + `std::vector<std::string>`。
- **三方实测**：
  - ftlc 0.5.5：cc=1，错误 `error: FTLC does not support C++ modules other than `import std;``（documented 不支持；ftlc 对 `import std;` 单独探针 cc=0 已接受，沙盒 hu.cpp）。
  - gcc 16.2.0：cc=1，`'vector' was not declared in this scope`；`-fmodules-ts` 也失败（`failed to read compiled module ... vector.gcm: No such file or directory`，需先构建 gcm）。
  - clang 23.1.7：cc=1，`header file <vector> ... cannot be imported because it is not known to be a header unit`。
- **FTM**：P1502R1 无独立宏。
- **结论**：ftlc-unsupported（documented，不报 issue）。
