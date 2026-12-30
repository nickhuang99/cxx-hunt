# 19-tuple-size — std::tuple_size

**判定：DIFF**

- **规范**：C++11；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++11 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-050/19-tuple-size/case.cpp:4:91: error: 'tuple_size_v' is not a member of 'std'`
  - clang err: `tasks/lib-050/19-tuple-size/case.cpp:4:91: error: no template named 'tuple_size_v' in namespace 'std'; did you mean 'tuple_size'?`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：tuple_size / tuple_size_v
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-9ofaoqvt

## DIFF 查重记录（candidate）

- 最小复现：`repro_min.cpp`（同目录）
- issue 草案：`issue-draft.md`
- 查重（GitHub api.github.com/search/issues，2026-12-30）：

```
# GitHub dedup search for a DIFF candidate: tuple_size_v
# API: api.github.com/search/issues (anonymous, repo:rysana-os/ftlc); date 2026-12-30
# ftlc version: 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
queries:
  repo:rysana-os/ftlc tuple_size_v                  -> total 2 hits (#1250 #769), both about format ranges, not a version gate
  repo:rysana-os/ftlc leak newer standard            -> 4 hits (#1365 #1373 #1494 #1383)
  same family (newer-standard library leak), distinct entity; no individual issue found
  conclusion: candidate — family #1365/#1373/#1383/#1494; exact entity std::tuple_size_v under -std=c++11
```
