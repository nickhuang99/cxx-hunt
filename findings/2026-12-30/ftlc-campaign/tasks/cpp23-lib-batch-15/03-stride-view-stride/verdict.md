# 03-stride-view-stride — std::ranges::stride_view<V>::stride, views::stride

**判定**：支持
**page**：`ranges/stride_view/stride`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/stride.html`）
**paper**：P1899R3
**why**：stride() member, size, random access, stride>len, base() identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d12e0c8a1a2fb09fde0cdb4243c86488 |
| clang 23.1.7 | 0 | 0 | d12e0c8a1a2fb09fde0cdb4243c86488 |
| ftlc 0.5.5 | 0 | 0 | d12e0c8a1a2fb09fde0cdb4243c86488 |

same_out=true

```
[03-stride-view-stride/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=d12e0c8a1a2fb09fde0cdb4243c86488 out=s1: 1 2 3 4 5 6 7 8 9 sz=9s2: 1 3 5 7 9 sz=5s3: 1 4 7 sz=3s4: 1 5 9 sz=3s5: 1 6 sz=2|stride=3 n=3 4 7|1 9|7|
  clang run_rc=0 md5=d12e0c8a1a2fb09fde0cdb4243c86488 out=s1: 1 2 3 4 5 6 7 8 9 sz=9s2: 1 3 5 7 9 sz=5s3: 1 4 7 sz=3s4: 1 5 9 sz=3s5: 1 6 sz=2|stride=3 n=3 4 7|1 9|7|
  ftlc run_rc=0 md5=d12e0c8a1a2fb09fde0cdb4243c86488 out=s1: 1 2 3 4 5 6 7 8 9 sz=9s2: 1 3 5 7 9 sz=5s3: 1 4 7 sz=3s4: 1 5 9 sz=3s5: 1 6 sz=2|stride=3 n=3 4 7|1 9|7|
```
