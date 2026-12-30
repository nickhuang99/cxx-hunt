# 12-duration-cast — 支持

**Feature**: std::chrono::duration_cast
**Paper / std**: C++17 constexpr 化 (P0092R1/P0425R0)

## 为什么引入（why）
duration_cast 截断转换实现期间；C++17 起 constexpr。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 c9972a31f718（constexpr、负值截断、double） |
| probe_constraint.cpp | 0 | 0 | 0 | gcc/clang `dcast_int_valid=0`；ftlc `dcast_int_valid=1` |

**Verdict: 支持** — case 正例三方一致且 constexpr 通过；probe_constraint 探针（同 #1044 家族）暴露 `duration_cast<int>(seconds)` 未被约束排除 → note 级，known #1044。
