# Issue draft — P2223R2 line splicing: ftlc does not trim U+000B / U+000C before the newline

**状态**：草稿（HP 复核后才提）。**查重**：2026-12-30 已查 GitHub（rysana-os/ftlc），无重复。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。
**类别**：lexer（翻译阶段 2）。

## 最小复现

`repro_vtab.cpp`（第 6 行 `\` 后紧跟一个真实的 0x0B 字节再换行；`cat -A` 显示为 `12\^K$`）：

```cpp
int main() { int a = 12\<0x0B>
34; return a == 1234 ? 0 : 1; }
```

```
ftlc -std=c++23 -O0 repro_vtab.cpp -o out    # rc=1: "error: unexpected character '\'"
gcc  -std=c++23 -O0 repro_vtab.cpp -o out    # rc=0（warning: backslash and newline separated by space），运行 rc=0
clang-23 -std=c++23 -O0 repro_vtab.cpp -o out # rc=0（warning: -Wbackslash-newline-escape），运行 rc=0
```

同形复现：`repro_formfeed.cpp`（`0x0C` form feed）—— 同样 gcc=0/clang=0/ftlc=1。

## 规范依据

- ISO C++ 工作稿（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.phases.html`，5.2 [lex.phases]/2）：
  "Each sequence comprising a backslash character (\) immediately followed by zero or more
  whitespace characters other than new-line followed by a new-line character is deleted,
  splicing physical source lines to form logical source lines."
- 同目录 `lex.pptoken.html` [lex.pptoken]/2 定义 whitespace 含：U+0020 space, U+0009 tab,
  new-line, **U+000b line tabulation**, **U+000c form feed**。
- cppreference 本地镜像 `language/translation_phases.html` phase 2 同文。
- P2223R2 是 C++23 的修订；但注意：`-std=c++17`/`-std=c++20` 下同一个 0x0B 复现三家也是
  ftlc=1 / gcc=0 / clang=0（实测），说明这是词法器对「空白字符」的集合定义缺口，
  不是 C++23 新语法未实现。

## 源码线索

`/tmp/rysana-os-ftlc-04df8fc/src/front/lexer.cpp:757` `splice_text()` 的 `splice_end` lambda：

```cpp
auto splice_end = [&](const char* q) -> const char* {
    const char* r = q + 1;
    while (r < e && (*r == ' ' || *r == '\t')) ++r;   // 只跳空格与 TAB
    if (r < e && *r == '\r' && r + 1 < e && r[1] == '\n') ++r;
    return r < e && *r == '\n' ? r + 1 : nullptr;
};
```

缺 U+000B / U+000C（以及 [lex.pptoken]/2 whitespace 集合的其余元素）。

## 期望 vs 实际

- 期望：`\` + (0x0B|0x0C) + 换行 被拼接，程序编译通过并返回 0。
- 实际：ftlc cc=1，`error: unexpected character '\'`。

## 查重记录（2026-12-30，GitHub API）

| 查询 | total | 命中 |
|---|---|---|
| `repo:rysana-os/ftlc line+splicing` | 1 | #1025 std::list::merge …（无关，open） |
| `repo:rysana-os/ftlc backslash` | 3 | #759 glob（closed）、#79 Windows（open）、#824 转义（closed）——均无关 |
| `repo:rysana-os/ftlc vertical+tab` | 0 | — |
| `repo:rysana-os/ftlc P2223` | 0 | — |
