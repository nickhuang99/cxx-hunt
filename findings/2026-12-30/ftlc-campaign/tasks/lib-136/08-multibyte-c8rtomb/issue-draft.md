# issue-draft — string/multibyte/c8rtomb

batch lib-136 / 08-multibyte-c8rtomb ; ftlc 0.5.9 (x64-linux); flags `-std=c++20 -O0`.

## repro_min.cpp
```cpp
#include <cuchar>
#include <cstdio>
#include <climits>
int main(){
  std::mbstate_t st{};
  char buf[MB_LEN_MAX] = {};
  size_t n = std::c8rtomb(buf, char8_t('a'), &st);
  std::printf("n=%d c=%c\n", (int)(n == 1), buf[0]);
}
```

## 实测 (-std=c++20 -O0, three-way)
- gcc   cc=1 run=None md5=None out='' err=/home/nick/workspace/01a2cbce-b043-7b79-89ee-2cd60401a3e4/findings/2026-12-30/ftlc-campaign/tasks/lib-136/08-multibyte-c8rtomb/repro_min.cpp:7:19: error: 'c8rtomb' is not a member of 'std'; did you mean 'wcrtomb'?
- clang cc=1 run=None md5=None out='' err=/home/nick/workspace/01a2cbce-b043-7b79-89ee-2cd60401a3e4/findings/2026-12-30/ftlc-campaign/tasks/lib-136/08-multibyte-c8rtomb/repro_min.cpp:7:19: error: no member named 'c8rtomb' in namespace 'std'
- ftlc  cc=0 run=0 md5=cfdefe0680cfd9554d275b8b412efaf4 out='n=1 c=a\n' err=

worker 不提 issue，草稿供 HP 复核 (dedup hits: 5; 见 dedup-search.txt).

## DIFF 归因（worker 复核注释）
- gcc16 libstdc++ `<cuchar>` 把 `mbrtoc8/c8rtomb` 挂在 `_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20` 上（需要 glibc `<uchar.h>` 提供 C23 函数）；本机 glibc `<uchar.h>` 无此函数（grep c8rtomb /usr/include/uchar.h = 0）。故 gcc/clang 编译失败是 libc/libstdc++ 工具链限制，不是 ftlc 差异；ftlc 自带实现, cc=0 run=0。查重见 dedup-search.txt（无直接对应 issue）。
