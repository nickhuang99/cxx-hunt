# 08-owning-view — std::ranges::owning_view

**判定**：支持
**page**：`ranges/owning_view`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/owning_view.html`）
**paper**：P0896R4
**why**：views::all on rvalue vector/string/move-only non-view range; base/size/borrowed_range identical

## 三方实测（-std=c++23 -O0；ftlc FTLC_NOCACHE=1）
| | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 21b872ef41b7af16e68a06752b6e085b |
| clang 23.1.7 | 0 | 0 | 21b872ef41b7af16e68a06752b6e085b |
| ftlc 0.5.5 | 0 | 0 | 21b872ef41b7af16e68a06752b6e085b |

same_out=true

```
[08-owning-view/case] compile: gcc=0 clang=0 ftlc=0
  gcc run_rc=0 md5=21b872ef41b7af16e68a06752b6e085b out=n=4 first=1 base=4 empty=0|d=4|mo_sum=30 n=3|hello reversed=olleh|
  clang run_rc=0 md5=21b872ef41b7af16e68a06752b6e085b out=n=4 first=1 base=4 empty=0|d=4|mo_sum=30 n=3|hello reversed=olleh|
  ftlc run_rc=0 md5=21b872ef41b7af16e68a06752b6e085b out=n=4 first=1 base=4 empty=0|d=4|mo_sum=30 n=3|hello reversed=olleh|
```
