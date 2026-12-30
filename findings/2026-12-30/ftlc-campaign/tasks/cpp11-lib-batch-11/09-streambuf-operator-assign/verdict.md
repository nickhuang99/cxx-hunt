# 09-streambuf-operator-assign — std::basic_streambuf::operator= (protected) — DIFF

**Feature**: std::basic_streambuf::operator= (protected)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_streambuf/operator=.html`  
**Standard**: N3337 §27.6.3.3 [streambuf.cons] / [streambuf.protected]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增 basic_streambuf 的受保护拷贝赋值：派生类内部可把 get/put 区域指针与 locale 从一个 streambuf 复制到另一个。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_streambuf/operator=.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 在派生类 Buf 内 expose_assign 调 operator=（合法路径），三方一致（md5 60a3d18e3b8b）。反例 neg1.cpp/repro_min.cpp 从外部调用 std::streambuf 的受保护成员 setg，repro_min2.cpp 从外部调用受保护的 operator=：gcc/clang 拒绝，ftlc 接受并运行。

## 判定
**Verdict: DIFF** — 正例三方一致；但 std::basic_streambuf / std::basic_ostream 的**受保护成员访问在 ftlc 下不检查**：`std::ostringstream s; s.rdbuf()->setg(0,0,0);` 与 `static_cast<std::streambuf&>(a) = b;` gcc=clang cc=1（'setg'/ 'operator=' is protected），ftlc cc=0 且能运行。对照探针 probe_user_class.cpp（用户自定义 class 的 protected 成员）三方都拒绝（ftlc cc=1），说明缺口在 ftlc 对**内嵌库类**（runtime prelude，user_class=false）的访问控制被 `check_func_access`/`check_member_access` 的 `!user_class` 早退跳过。同根因见 10/19/20。证据：repro_min.cpp、repro_min2.cpp、probe_user_class.cpp、dedup-search.txt、issue-draft.md。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
