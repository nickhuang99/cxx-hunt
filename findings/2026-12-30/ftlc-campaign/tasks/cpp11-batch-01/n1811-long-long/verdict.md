# N1811 — long long（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `b23e19ff12a4`）。

## 为什么引入（[why]）
C++98 只规定 `long long` 可作为扩展；C++11 [lex.type]/[basic.fundamental] 把 `long long` 与 `unsigned long long` 定为标准整数类型（至少 64 位价值）。

## 用例
- `case.cpp`：`9000000000000000000LL`、`18446744073709551615ULL`、`1ULL<<63`、`LLONG_MAX==9223372036854775807LL`、`static_assert(sizeof(long long)>=8)`；输出 `9000000000000000000 18446744073709551615 -9000000000000000000 1` 与 `9223372036854775808`。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 b23e19ff12a4。
外围探针（模板、long/long long 重载、LLONG_MIN）三方一致。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/basic.fundamental.html`；cppreference `11.html` N1811（gcc Yes / clang Yes）。
