# N1757 — Right angle brackets（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `bda9ed8b156c`，输出 `1 2 7 3 5`）。

## 为什么引入（[why]）
C++98 中 `vector<vector<int>>` 被最大 munch 规则切成 `>>`（右移 token），模板实参表无法用 `>>` 闭合；N1757 在 [temp.names] 增加分裂特例，使 `>>` 可闭合模板，同时保留真正的右移。

## 用例
- `case.cpp`：`vector<vector<int>>`、`Wrapper<Wrapper<int>>`、`map<int, vector<int>>`、三层嵌套 `vector<vector<vector<int>>>`，并同时验证 `x >> 1` 仍是右移；输出 `1 2 7 3 5`。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0，stdout 相同 md5 bda9ed8b156c。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/`（[temp.names]）；cppreference `11.html` N1757（gcc 4.3 / clang Yes）。
