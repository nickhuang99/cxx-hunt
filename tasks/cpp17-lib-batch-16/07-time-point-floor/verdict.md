# 07-time-point-floor — 支持

**Feature**: std::chrono::floor (time_point overload)
**Paper / std**: P0092R1 (C++17)

## 为什么引入（why）
time_point 的 floor（ToDuration 必须是 duration 特化）。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 ccb20f3fcc9b |

**Verdict: 支持** — case 正例三方一致（含 constexpr）。约束探针：time_point floor/ceil/round 的约束缺口记为 known #1142（并链接 known #1044），本目录 note 级记录。
