# 16-unordered-map-emplace-hint — 支持

**Feature**: unordered_map::emplace_hint  (container/unordered map/emplace hint)
**Paper**: C++11 [unord.req]

## 为什么引入（why）
C++11 emplace_hint：unordered_map 带 hint 的就地构造（hint 只提示不强制）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/emplace_hint.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 f5b1bc30ed94（emplace_hint 插入/重复返回既有元素、异常回滚、piecewise_construct）。
neg1.cpp 三方全拒（1/1/1）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 f5b1bc30ed94 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 三方 cc=0/run=0 同 md5 f5b1bc30ed94；neg1 三方全拒(1/1/1)

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
