# Issue draft — P2201R1: ftlc accepts adjacent string literals with conflicting encoding prefixes

**状态**：草稿（HP 复核后才提）。**查重**：2026-12-30 已查 GitHub（rysana-os/ftlc），无重复。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。
**类别**：lexer / 翻译阶段 5（string-literal 拼接校验）。

## 最小复现

`ext_mixed_concat_accepted.cpp`：

```cpp
int main() {
    const void* p = (const void*)(U"a" u"b");
    return p == nullptr;
}
```

第二例：`ext_mixed_L_u8.cpp`（`L"a" u8"b"`）同样的三方分歧。

```
ftlc -std=c++23 -O0 ext_mixed_concat_accepted.cpp -o out     # rc=0，静默接受，运行 rc=0
gcc  -std=c++23 -O0 ext_mixed_concat_accepted.cpp -o out     # rc=1: error: concatenation of string literals with conflicting encoding prefixes
clang-23 -std=c++23 -O0 ext_mixed_concat_accepted.cpp -o out # rc=1: error: unsupported non-standard concatenation of string literals
```

控制组：`L"a" "b"`（Table 13 合法组合）三家全 rc=0；`ext_mixed_concat_accepted.cpp` 在
`-std=c++20` 下也同样是 gcc=1 / clang=1 / ftlc=0。

## 规范依据

- ISO C++ 工作稿（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.string.html`，5.13.5 [lex.string]/7）：
  "The string-literal s in any sequence of adjacent string-literal s shall have at most one
  unique encoding-prefix among them. The common encoding-prefix of the sequence is that
  encoding-prefix, if any."
  Table 13 只列出合法组合（同前缀或 前缀+narrow）；其余一律 ill-formed（P2201R1，C++23）。
- cppreference 本地镜像 `language/string_literal.html` Concatenation 段：
  "(until C++23) Any other combination is conditionally supported with implementation-defined
  semantics. (since C++23) Any other combination is ill-formed."

## 期望 vs 实际

- 期望：`U"a" u"b"` / `L"a" u8"b"` 编译失败（非零 rc，带诊断）。
- 实际：ftlc cc=0，无任何诊断，程序正常链接运行。

## 查重记录（2026-12-30，GitHub API）

| 查询 | total | 命中 |
|---|---|---|
| `repo:rysana-os/ftlc string+literal+concatenation` | 0 | — |
| `repo:rysana-os/ftlc encoding+prefix` | 1 | #768 std::chrono::parse …（无关，open） |
| `repo:rysana-os/ftlc conflicting+encoding` | 0 | — |
| `repo:rysana-os/ftlc mixed+string`、`wide+string+literal` | 未完成 | 命中 GitHub 匿名 rate limit（120.36.178.136），记录诚实注明，未计入结论 |
