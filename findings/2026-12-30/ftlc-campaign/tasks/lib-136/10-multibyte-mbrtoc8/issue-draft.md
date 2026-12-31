# issue-draft — string/multibyte/mbrtoc8

batch lib-136 / 10-multibyte-mbrtoc8 ; ftlc 0.5.9 (x64-linux); flags `-std=c++20 -O0`.

## repro_min.cpp
```cpp
#include <cuchar>
#include <cstdio>
int main(){
  std::mbstate_t st{};
  char8_t c = 0;
  const char s[] = "a";
  size_t r = std::mbrtoc8(&c, s, 1, &st);
  std::printf("r=%d c=%d\n", (int)r, (int)c);
}
```

## 实测 (-std=c++20 -O0, three-way)
- gcc   cc=1 run=None md5=None out='' err=/home/nick/workspace/01a2cbce-b043-7b79-89ee-2cd60401a3e4/findings/2026-12-30/ftlc-campaign/tasks/lib-136/10-multibyte-mbrtoc8/repro_min.cpp:7:19: error: 'mbrtoc8' is not a member of 'std'; did you mean 'mbrtowc'?
- clang cc=1 run=None md5=None out='' err=/home/nick/workspace/01a2cbce-b043-7b79-89ee-2cd60401a3e4/findings/2026-12-30/ftlc-campaign/tasks/lib-136/10-multibyte-mbrtoc8/repro_min.cpp:7:19: error: no member named 'mbrtoc8' in namespace 'std'
- ftlc  cc=0 run=0 md5=e8467acaa55bc646511434ca3c802d42 out='r=1 c=97\n' err=

worker 不提 issue，草稿供 HP 复核 (dedup hits: 5; 见 dedup-search.txt).

## DIFF 归因（worker 复核注释）
- gcc16 libstdc++ `<cuchar>` 把 `mbrtoc8/c8rtomb` 挂在 `_GLIBCXX_USE_UCHAR_C8RTOMB_MBRTOC8_CXX20` 上（需要 glibc `<uchar.h>` 提供 C23 函数）；本机 glibc `<uchar.h>` 无此函数（grep c8rtomb /usr/include/uchar.h = 0）。故 gcc/clang 编译失败是 libc/libstdc++ 工具链限制，不是 ftlc 差异；ftlc 自带实现, cc=0 run=0。查重见 dedup-search.txt（无直接对应 issue）。
