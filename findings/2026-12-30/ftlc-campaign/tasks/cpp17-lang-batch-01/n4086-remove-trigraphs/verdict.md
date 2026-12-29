# N4086 — Removing trigraphs

## 判定
**支持**

## 为什么引入（[why]）
三字母组（??= ??/ ??' ??( ??) ??! ??< ??> ??-）现实中从未被使用、只在 IBM 终端兼容里出现，且会破坏字符串与注释；C++17 移除替换阶段。
依据：cppreference language/translation_phases（C++17 起 trigraphs 不替换）；gcc 在 -std=c++17 给出 `-Wtrigraphs` 警告 "trigraph ... ignored"。

## 用例
- `case.cpp`：字面量 `"??=??/??'??(??)??!??<??>??-"` 长度必须是 27（若发生替换则变短），三方 printf 并返回 0。
- `neg_not_tokens.cpp`：`x ??= 1;` 不再是合法 token，应拒。
- 补充探针（探针，不落盘）：`"??/"` 单独出现 len==2 三方一致；行注释尾 `// ... ??/` 三方都不再续行（gcc/clang 给 -Wtrigraphs 警告）。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | neg_not_tokens.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `... len=27`（warning trigraph ignored） | cc=1 |
| clang 23.1.7 | cc=0 run=0 `... len=27`（warning trigraph ignored） | cc=1 |
| ftlc 0.5.5 | cc=0 run=0 `... len=27`（无警告） | cc=1 `expected an expression but found '?'` |

输出 md5 三方一致：33a2e3484a36。
