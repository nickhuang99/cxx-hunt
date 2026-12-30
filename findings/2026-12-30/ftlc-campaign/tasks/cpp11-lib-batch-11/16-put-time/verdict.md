# 16-put-time — std::put_time — 支持

**Feature**: std::put_time  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/put_time.html`  
**Standard**: N2071 进入 N3337 §27.7 [std.manip]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增 std::put_time：按 strftime 格式把 std::tm 格式化输出（含 %% 转义）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/put_time.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 输出 %Y-%m-%d %H:%M:%S、%H:%M、%j %w、"100%%" 四种格式。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 13f8fd1cb610）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
