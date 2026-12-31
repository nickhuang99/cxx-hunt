# 08-multibyte-c8rtomb — string/multibyte/c8rtomb

**判定：DIFF**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/multibyte/c8rtomb.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20 P0482R6
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-136/08-multibyte-c8rtomb/case.cpp:7:19: error: 'c8rtomb' is not a member of 'std'; did you mean 'wcrtomb'?`
  - clang err: `tasks/lib-136/08-multibyte-c8rtomb/case.cpp:7:19: error: no member named 'c8rtomb' in namespace 'std'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：c8rtomb converts char8_t to char (C locale)
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-ydps7iij

## DIFF 材料
- `repro_min.cpp`：最小复现（同 case.cpp）
- `dedup-search.txt`：本地 issues 缓存查重（5 条命中）
- `issue-draft.md`：issue 草稿（worker 不提 issue）

## DIFF 归因（worker 复核注释）
- gcc16 libstdc++ `<cuchar>` 把 `mbrtoc8/c8rtomb` 挂在 `_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20` 上（需要 glibc `<uchar.h>` 提供 C23 函数）；本机 glibc `<uchar.h>` 无此函数（grep c8rtomb /usr/include/uchar.h = 0）。故 gcc/clang 编译失败是 libc/libstdc++ 工具链限制，不是 ftlc 差异；ftlc 自带实现, cc=0 run=0。查重见 dedup-search.txt（无直接对应 issue）。
