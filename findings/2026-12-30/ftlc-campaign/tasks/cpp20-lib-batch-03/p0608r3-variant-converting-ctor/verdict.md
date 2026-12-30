# p0608r3-variant-converting-ctor — DR17: A sane variant converting constructor (P0608R3)

**判定：支持**

- **规范**：cppreference `utility/variant/variant.html`（converting constructor：narrowing 不考虑、指针/数组到 bool 不考虑）；ISO `[variant.ctor]`；P0608R3。
- **为什么引入**：避免 `variant<string,bool> v = "abc"` 选到 bool（数组→指针→bool 转换）以及 int→bool 这类窄化/意外选择。
- **正例**：case.cpp：`variant<string,bool> v1 = "abc"` 与 `variant<bool,string> v2 = "xyz"` 都选中 string；`static_assert(is_constructible_v<variant<long,string>, int>)`；三方 cc=0 run_rc=0，stdout md5 ad8f044d91272daddc80d0b308849349 一致（`v1=abc idx=0 v2=xyz idx=1`）。
- **边界/负例**：`!is_constructible<variant<bool>, int>`、`!is_constructible<variant<bool>, const char*>`、`!is_constructible<variant<double,string>, int>`（int→double 属窄化）、`is_constructible<variant<bool>, bool>` 三方同过。
- **FTM**：`__cpp_lib_variant` 同 P0602（ftlc 202102L vs 202106L，#701 族）。
- **结论**：支持。
