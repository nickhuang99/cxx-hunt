# 19-ostream-operator-assign-deleted — basic_ostream::operator= (protected + deleted copy) — DIFF

**Feature**: basic_ostream::operator= (protected + deleted copy)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/operator=.html`  
**Standard**: N3337 §27.7.3.3 [ostream.cons] / [ostream]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 规定 basic_ostream 的拷贝赋值是 protected 且 =delete，移动赋值也是 protected —— 普通流对象不可赋值，只有派生类内部能用。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/operator=.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 static_assert 验证 ostream/ostringstream 非 CopyAssignable、ostringstream 可 MoveAssignable（三方一致 md5 a1426aefae86）。neg1.cpp/repro_min.cpp：`std::cout = std::move(s);` 期望被拒。

## 判定
**Verdict: DIFF** — 正例三方一致；neg1/repro_min 的 `std::cout = std::move(s)` gcc=clang cc=1（'operator=' is protected / is protected within this context），ftlc cc=0 run=0 —— ftlc 未对 std::basic_ostream 的受保护成员做访问检查。同根因见 09（issue-draft.md 合并写于 09）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
