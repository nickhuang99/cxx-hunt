# 16-uninitialized-fill-n — 支持

**Feature**: std::uninitialized_fill_n
**Paper / std**: C++17 ExecutionPolicy overload (P0336R1?) / <memory>

## 为什么引入（why）
在未初始化存储上构造 count 个对象；C++17 增加 ExecutionPolicy 重载。

## 本地文档
cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/…`（见 cmd.txt / result.txt 同目录）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。

## 穿透性用例
case.cpp：典型用法 + 边界/负值 + constexpr/static_assert 断言；探针见同目录 probe_*.cpp。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | 输出一致 md5 c0d607f132d8（平凡型 + std::string + count=0） |
| probe_execpolicy.cpp | 0 | 0 | 0 | 输出一致 md5 2e3699dfa14c（execution::seq 重载） |

**Verdict: 支持** — 三方一致，含 C++17 execution-policy 重载。
