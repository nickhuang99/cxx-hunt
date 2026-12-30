# 03-basic-filebuf-operator-assign — std::basic_filebuf::operator=(basic_filebuf&&) — 支持

**Feature**: std::basic_filebuf::operator=(basic_filebuf&&)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/operator=.html`  
**Standard**: N3337 §27.9.1.2 [filebuf]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 让 basic_filebuf 支持移动赋值：把已打开文件的所有权与缓冲状态转移给目标对象，源对象变为未打开 —— 让 filebuf 可放进可移动容器/返回函数。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/operator=.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 走 cppreference 示例：打开 ifstream/ofstream，`*fin.rdbuf() = std::move(*fout.rdbuf())`，检查移动后 fout 关闭、fin 保持打开并读不到原内容（fail=1）。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 c93c8bac3dce）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
