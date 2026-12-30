# 11-printf-family — printf / fprintf / sprintf / snprintf — 支持

**Feature**: printf / fprintf / sprintf / snprintf  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/c/fprintf.html`  
**Standard**: N3337 §27.9.2 [c.files]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 在 <cstdio> 中保留 C 的格式化输出家族并提供 std:: 命名空间版本（printf/fprintf/sprintf/snprintf），snprintf 的截断与返回值语义在 C99 起标准化。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/c/fprintf.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 覆盖 printf 返回值、snprintf 多格式（%#x/%+d/%c）与截断（返回值=完整长度、缓冲被截）、sprintf、fprintf 到 tmpfile 后回读。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 33a3d03c5881）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
