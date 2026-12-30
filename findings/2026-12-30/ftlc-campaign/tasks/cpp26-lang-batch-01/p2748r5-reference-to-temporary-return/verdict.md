# p2748r5-reference-to-temporary-return — P2748R5 Disallow binding a returned reference to a temporary

**判定：DIFF**

- **规范依据**：P2748R5（C++26）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/stmt.return.html` [stmt.return]（`If the return type of the function is a reference type and a return statement binds the returned reference to the result of a temporary expression, the program is ill-formed (since C++26)`）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/return.html`
- **为什么引入**：C++23 只把返回临时对象的引用定为 UB；P2748R5 升级为 ill-formed，让悬垂返回在编译期被发现。
- **正例** `case.cpp`：`static const int k = 7; const int& good() { return k; }` 与 `int&& good_rref()`（静态对象）三方 cc=0、run_rc=0、stdout `7 3`（md5 `2f363bc9f650f674a967b54f559917ff`）一致。
- **反例（DIFF）** `neg_return_ref.cpp` / `min.cpp`（`const int& f() { return 42; }`）、`neg_return_member_of_temp.cpp`（`return S{1}.x;`）、`neg_rref.cpp`（`int&& h() { return 1 + 1; }`）：
  gcc 16.2：`error: returning reference to temporary [-Wreturn-local-addr]`（cc=1）；clang 23.1.7：`error: returning reference to local temporary object`（cc=1）；**ftlc 0.5.5 cc=0**，最多出 `warning: returning a reference to a temporary [-Wreturn-local-addr]`。
- **已知关联**：#1254（open）"ftlc accepts non-const lvalue reference bound to a class-type prvalue (auto& r = make())"——同为引用绑定到临时对象方向的放宽，但那是变量初始化的 auto& 情形，本批是 return 语句（P2748R5）；记录为相关，不合并。
- **查重**：`returning+reference+to+temporary` 0 命中；`return+reference` 206 命中（含 #1254 相关）；`returning+reference+to+temporary+ill-formed` 见 dedup-search。
- **结论**：正例=支持，ftlc 只警告不拒绝悬垂引用返回 → **DIFF（候选 bug）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
