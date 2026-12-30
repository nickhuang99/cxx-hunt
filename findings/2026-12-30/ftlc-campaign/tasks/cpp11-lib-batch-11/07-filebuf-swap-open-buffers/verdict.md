# 07-filebuf-swap-open-buffers — basic_filebuf::swap 深探（两个已打开输出缓冲） — 支持

**Feature**: basic_filebuf::swap 深探（两个已打开输出缓冲）  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap.html`  
**Standard**: N3337 §27.9.1.3 [filebuf.members]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
验证 swap 不只是换 is_open 标志：两个都有待写数据的打开输出 filebuf 交换后，后续写入应落入对方原打开的文件，关闭时各自刷出。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 打开 p1/p2 两个输出 filebuf，各写 AA/BB，swap 后 f1 写 cc（应落 p2）、f2 写 dd（应落 p1），关闭后回读两文件内容。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 a0d3f39acbfc：p1=[AAdd]、p2=[BBcc]）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
