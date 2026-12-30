# p2870r3-remove-reserve-noarg — Removing function overload of std::basic_string::reserve() that takes no argument

**判定：支持**

- **规范**：P2870R3；P2870R3 移除 std::basic_string::reserve() 无参重载（C++20 弃用，C++26 移除）。
- **文档**：cppreference string/basic_string/reserve.html；ISO [string.capacity]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：ftlc 已执行移除：s.reserve() 在 -std=c++26 下 cc=1 'too few arguments to function call'（符合 P2870R3）；gcc=clang cc=0 仍接受（libstdc++16.2 的 basic_string.h:1339 仍声明该重载，只发 deprecation warning）→ ftlc 正确、gcc/clang 滞后（不算 ftlc 差异）；补充探针：-std=c++20/23 下 ftlc 同样拒 → 已知 #1297（C++20 方向），不再报

