# 06-iterator-data — std::data

**判定：DIFF**

- **规范**：C++14；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++14 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-048/06-iterator-data/case.cpp:5:59: error: 'data' is not a member of 'std'`
  - clang err: `tasks/lib-048/06-iterator-data/case.cpp:5:59: error: no member named 'data' in namespace 'std'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::data 容器/数组（C++17 特性，-std=c++14 下三方实测）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-cj5v5v1g

## DIFF 查重记录（candidate）

- 最小复现：`repro_min.cpp`（同目录）
- issue 草案：`issue-draft.md`
- 查重（GitHub api.github.com/search/issues，2026-12-30）：

```
# GitHub dedup search for a DIFF candidate: std::data
# API: api.github.com/search/issues (anonymous, repo:rysana-os/ftlc); date 2026-12-30
# ftlc version: 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
queries:
  repo:rysana-os/ftlc "std::data"                   -> total 144 (unrelated: view/shape/push_back/...), none about a C++14 leak
  repo:rysana-os/ftlc leak newer standard            -> 4 hits (#1365 #1373 #1494 #1383)
  same family (newer-standard library leak), distinct entity; no individual issue found
  conclusion: candidate — family #1365/#1373/#1383/#1494; exact entity std::data
```
