# 01-types-is-within-lifetime-is-within-lifetime — is_within_lifetime — 拒绝

**Feature**: is_within_lifetime  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/initializer_list.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
utility（pair / bitset / function / placeholders / va_arg）+ types/is_within_lifetime；本页属于 `types/is within lifetime`（is_within_lifetime）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/initializer_list.html`
- 清单 `../features.tsv`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
`case.cpp` 覆盖该成员的最小穿透性用法与边界检查（见源码与 `result.txt`）。

- gcc   cc=1 run=n/a stdout md5=-
- clang cc=1 run=n/a stdout md5=-
- ftlc  cc=1 run=n/a stdout md5=-
- same_out=false


## 判定
**Verdict: 拒绝** — 三方一致拒绝（version gate / 非 C++11 实体或非法用法）gcc=1 clang=1 ftlc=1

三方一致拒绝：该实体在 -std=c++11 下不可用（版本门 / 非法用法），按四态判「拒绝」。
stderr: gcc=lib-096/01-types-is-within-lifetime-is-within-lifetime/case.cpp:6:50: error: 'is_within_lifetime' is n
        ftlc=lib-096/01-types-is-within-lifetime-is-within-lifetime/case.cpp:6:45: error: use of undeclared identif

详见 `case.cpp` / `cmd.txt` / `result.txt`。
