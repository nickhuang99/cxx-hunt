# 06-filebuf-operator-assign-deleted — basic_filebuf::operator= (deleted copy) — 支持

**Feature**: basic_filebuf::operator= (deleted copy)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/operator=.html`  
**Standard**: N3337 §27.9.1.2 [filebuf]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 把 basic_filebuf 的拷贝赋值/拷贝构造显式删除（只保留移动），防止两个 filebuf 共享同一 FILE* 导致双关闭。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/operator=.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 static_assert 验证 !is_copy_assignable / !is_copy_constructible / is_move_assignable；neg1.cpp 直接写 `a = b`（拷贝赋值）要求三方拒绝。

## 判定
**Verdict: 支持** — case 三方一致（md5 3524e1aa3a1a）；neg1 三方全部 cc=1 拒绝（gcc: use of deleted function；clang: overload resolution selected deleted operator '='；ftlc: call to deleted copy assignment operator of 'std::filebuf'）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
