# 02-duration-ceil — DIFF

**Feature**: std::chrono::ceil (duration overload)
**Paper / std**: P0092R1 (C++17)

## 为什么引入（why）
同 floor：ceil 把 duration 向上取整到 ToDuration，C++17 加入并 constexpr。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 02ac53638d9e |
| probe_sfinae.cpp | 0 | 0 | 0 | gcc/clang `ceil_int_valid=0`；ftlc `ceil_int_valid=1` |

**Verdict: DIFF** — case 正例三方一致；probe_sfinae/repro_min 探针暴露 `ceil<int>(seconds)` 未被约束排除，known #1044（chrono.hpp:245）。
