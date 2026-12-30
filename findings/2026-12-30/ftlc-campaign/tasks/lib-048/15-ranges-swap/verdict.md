# 15-ranges-swap — ranges::swap

**判定：DIFF**

- **规范**：C++14；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++14 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-048/15-ranges-swap/case.cpp:4:31: error: 'std::ranges' has not been declared`
  - clang err: `tasks/lib-048/15-ranges-swap/case.cpp:4:31: error: no member named 'ranges' in namespace 'std'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::ranges::swap（C++20 特性，-std=c++14 下三方实测）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-cj5v5v1g

## DIFF 查重记录（candidate）

- 最小复现：`repro_min.cpp`（同目录）
- issue 草案：`issue-draft.md`
- 查重（GitHub api.github.com/search/issues，2026-12-30）：

```
# GitHub dedup search for a DIFF candidate: ranges::swap
# API: api.github.com/search/issues (anonymous, repo:rysana-os/ftlc); date 2026-12-30
# ftlc version: 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
queries:
  repo:rysana-os/ftlc ranges::swap c++14            -> total 0
  repo:rysana-os/ftlc leak newer standard            -> 4 hits (#1365 #1373 #1494 #1383)
  #1373 is the closest (C++17: <ranges> visible), ours is the same family one standard down
  conclusion: candidate — family #1365/#1373/#1383/#1494; exact entity ranges::swap under -std=c++14
```
