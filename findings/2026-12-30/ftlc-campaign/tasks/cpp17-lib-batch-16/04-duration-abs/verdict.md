# 04-duration-abs — DIFF

**Feature**: std::chrono::abs (duration overload)
**Paper / std**: P0092R1 (C++17)

## 为什么引入（why）
C++17 加了 duration 的 abs（只在有符号 Rep 上参与重载）。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 9162acb7a6e2 |
| probe_unsigned.cpp | 1 | 1 | 0 | gcc/clang 拒（no matching function）；ftlc 接受并输出 `abs_unsigned=1` |

**Verdict: DIFF** — case 正例三方一致；probe_unsigned 探针对 `duration<unsigned>` 调 abs：gcc/clang 拒、ftlc 接受 → 缺 is_signed 约束，known #997 section 3（chrono.hpp:224）。
