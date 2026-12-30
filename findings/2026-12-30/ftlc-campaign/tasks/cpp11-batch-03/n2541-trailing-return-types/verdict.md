# n2541-trailing-return-types — DIFF

**Feature**: Trailing function return types — N2541 — ISO C++11 [dcl.fct]/1.3（`T D` 中 `trailing-return-type` 存在时 `T` 必须是单个 `auto`）
**Why introduced**: 把函数返回类型放到参数表之后，使返回类型可以用参数名写 `decltype(a+b)` —— 模板中「由参数推导返回类型」的前提（C++11 前只能靠类内 typedef 技巧）。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/function.html`（"trailing return type" 一节）；`/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.fct.html` 1.3: "If the trailing-return-type is present, T shall be the single type-specifier auto"。

## 正例（case.cpp，穿透）
`auto f1(int)->int`；模板 `auto add(T,U) -> decltype(a+b)`（含 double 实例化）；成员 `auto tail(T&) -> decltype(c.back())`；依赖类型 `auto g<T>() -> typename T::type`（访问 `T::value`）；`auto name() -> const char*`；`std::is_same<decltype(add(1,2)), int>`。
- 三方 cc=0 run=0，stdout 逐字节相同 md5 `2741cd3c871b749161be4ce393f82c83`：`f1=42 / add=3 d=3.5 / g=31 / name=ok / same_type=1`。

## 负例 / 边界
- `neg_nonauto_trailing.cpp` / `repro_trailing_nonauto.cpp`（2 行最小复现）：`int b() -> int { return 2; }` —— 违反 [dcl.fct]/1.3（trailing-return-type 时 decl-specifier 必须是单个 auto）。
  - gcc 16.2.0 cc=1 `error: 'b' function with trailing return type not declared with 'auto' type specifier`
  - clang 23.1.7 cc=1 `error: function with trailing return type must specify return type 'auto', not 'int'`
  - **ftlc 0.5.5 cc=0**（无诊断），二进制运行 rc=5（返回 b()*2 的值）
- 同族探针（三者皆同结论）：`tr_nonauto.cpp`（+合法 a()）gcc=clang cc=1 / ftlc cc=0；`tr_nonauto_void.cpp`（`void v() -> void {}`）gcc=clang cc=1 / ftlc cc=0；`tr_decltype.cpp`（`decltype(0) d() -> int`）gcc=clang cc=1 / ftlc cc=0。`tr_mismatch.cpp` 亦 ftlc cc=0。
- `tr_ok.cpp`（仅合法 auto 版本）三方一致 rc=1。
- `e_tr_multi.cpp`（`auto f()->int, g()->int;`）：gcc 0、ftlc 0、clang 1（clang 按 [dcl.decl] 更严）—— 不是 gcc=clang，不计 DIFF。
- 源码线索：`src/front/parse_decls.cpp:4556` `else if (accept(Tok::Arrow))` 分支直接解析 `type_name()` 作为返回类型，未校验前置 decl-specifier 是否仅为 `auto`（`auto_trailing_return()` 只在决定 `is_auto` 推导时使用）。

## 判定：DIFF
trailing return type 功能本身支持（正例三方一致）；但 **非法写法（非 auto 的 trailing-return-type）被 ftlc 接受** → 候选 bug，见 `repro_trailing_nonauto.cpp` / `issue-draft.md` / `dedup-search.txt`（gcc/clang 一致拒绝）。
