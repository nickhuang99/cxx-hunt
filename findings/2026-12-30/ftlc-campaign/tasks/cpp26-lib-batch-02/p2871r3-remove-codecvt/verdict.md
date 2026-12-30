# p2871r3-remove-codecvt — Removing deprecated Unicode conversion facets (<codecvt>)

**判定：支持**

- **规范**：P2871R3；P2871R3 移除已弃用的 Unicode 转换 facet 头 <codecvt> 及其 codecvt_utf8/codecvt_utf16/wstring_convert 等。
- **文档**：cppreference locale/codecvt.html；ISO [depr.locale.category]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：三方 -std=c++26 均仍提供 <codecvt>：std::wstring_convert<std::codecvt_utf8<wchar_t>> 编译运行一致 '2 hi'（cc=0）→ 三方行为一致（都未执行该移除，gcc 16.2 libstdc++ 头仍实现）；ftlc 与 gcc/clang 无差异，不构成 DIFF

