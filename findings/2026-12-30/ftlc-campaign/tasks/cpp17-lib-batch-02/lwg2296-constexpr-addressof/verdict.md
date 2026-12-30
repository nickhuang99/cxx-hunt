# lwg2296-constexpr-addressof — 支持

**判定：支持**

- **规范**：LWG2296；cppreference memory/addressof.html；ISO [specialized.addressof]。
- **为什么引入**：C++17 前 addressof 非 constexpr，无法在常量表达式中绕过重载的 operator&；LWG2296 加 constexpr。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_addressof_constexpr：gcc=clang=201603L，ftlc 未定义 → 属已知 #701（case 的 static_assert(addressof) 三方通过）
- **判定：支持**。
