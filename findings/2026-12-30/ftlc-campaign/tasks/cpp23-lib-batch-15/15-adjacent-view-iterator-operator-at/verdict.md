# 15-adjacent-view-iterator-operator-at — adjacent_view<V,N>::iterator operator[]

**判定**：支持
**page**：`ranges/adjacent_view/iterator/operator_at`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/adjacent_view/iterator/operator_at.html`）
**paper**：P2321R2
**why**：it[i] tuple<int&,int&,int&> for adjacent<3> identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 114cd8074882399a6d0cba6813dad6c7 |
| clang 23.1.7 | 0 | 0 | 114cd8074882399a6d0cba6813dad6c7 |
| ftlc 0.5.5 | 0 | 0 | 114cd8074882399a6d0cba6813dad6c7 |

same_out=true

```
[15-adjacent-view-iterator-operator-at/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=114cd8074882399a6d0cba6813dad6c7 out=0:123 1:234 2:345 3:456 4:567 |12 3|
  clang run_rc=0 md5=114cd8074882399a6d0cba6813dad6c7 out=0:123 1:234 2:345 3:456 4:567 |12 3|
  ftlc run_rc=0 md5=114cd8074882399a6d0cba6813dad6c7 out=0:123 1:234 2:345 3:456 4:567 |12 3|
```
