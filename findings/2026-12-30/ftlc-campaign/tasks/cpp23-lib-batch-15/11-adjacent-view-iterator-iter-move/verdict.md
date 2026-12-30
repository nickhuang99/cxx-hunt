# 11-adjacent-view-iterator-iter-move — adjacent_view<V,N>::iterator iter_move

**判定**：支持
**page**：`ranges/adjacent_view/iterator/iter_move`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/iterator/iter_move.html`）
**paper**：P2321R2
**why**：tuple<T&&,...,T&&> result and payload moved; rvalue reference tuple identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 787dc4a66843d7b3285f01b63f81fc3b |
| clang 23.1.7 | 0 | 0 | 787dc4a66843d7b3285f01b63f81fc3b |
| ftlc 0.5.5 | 0 | 0 | 787dc4a66843d7b3285f01b63f81fc3b |

same_out=true

```
[11-adjacent-view-iterator-iter-move/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=787dc4a66843d7b3285f01b63f81fc3b out=aa,bb left=[aa][bb]|1,2 w=123|
  clang run_rc=0 md5=787dc4a66843d7b3285f01b63f81fc3b out=aa,bb left=[aa][bb]|1,2 w=123|
  ftlc run_rc=0 md5=787dc4a66843d7b3285f01b63f81fc3b out=aa,bb left=[aa][bb]|1,2 w=123|
```
