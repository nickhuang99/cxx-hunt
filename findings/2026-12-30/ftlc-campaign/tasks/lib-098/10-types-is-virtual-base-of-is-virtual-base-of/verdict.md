# 10-types-is-virtual-base-of-is-virtual-base-of — is_virtual_base_of — 拒绝

**Feature**: is_virtual_base_of  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/alignment_of.html`  
**Standard**: N3337  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
types（numeric_limits / climits / type_traits / type_info / type_index）；本页属于 `types/is virtual base of`（is_virtual_base_of）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/alignment_of.html`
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
stderr: gcc=lib-098/10-types-is-virtual-base-of-is-virtual-base-of/case.cpp:5:50: error: 'is_virtual_base_of' is n
        ftlc=lib-098/10-types-is-virtual-base-of-is-virtual-base-of/case.cpp:5:45: error: use of undeclared identif

详见 `case.cpp` / `cmd.txt` / `result.txt`。
