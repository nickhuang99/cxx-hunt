# 08-std-swap-fstream — std::swap(std::basic_fstream) 等流类 — 支持

**Feature**: std::swap(std::basic_fstream) 等流类  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap2.html`  
**Standard**: N3337 §27.9.1 [fstreams]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 给 basic_ifstream/basic_ofstream/basic_fstream 可移动构造/交换，使 std::swap 能交换两个已打开的流对象。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap2.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 打开 ifstream a，std::swap(a,b) 后检查 b 打开并从 b 读到 "stream"，另用 ofstream 交换后写文件。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 7961abd941f3）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
