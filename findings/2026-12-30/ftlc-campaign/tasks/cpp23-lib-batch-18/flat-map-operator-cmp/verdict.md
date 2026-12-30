# flat-map-operator-cmp — 判定: 支持

**特性**：operator==,<=>(std::flat_map) | **page**：`flat_map/operator_cmp` | **paper**：P0429R9
**为什么引入**：为什么引入：P0429R9 flat_map 适配器非成员 operator== / operator<=> 直接转发到下层容器比较。
**引用**：cppreference 本地镜像 `en/cpp/container/flat_map/operator_cmp.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1e900f3ee987311a7445f470536ea712 | `'eq=1 ne=1 szdiff_eq=0\nr1eq=1 r2ne=1 lt_ab=0 gt_ad=1 lt_ae=1\nr3gt=1 r4lt=1\n'` |
| clang 23.1.7 | 0 | 0 | 1e900f3ee987311a7445f470536ea712 | `'eq=1 ne=1 szdiff_eq=0\nr1eq=1 r2ne=1 lt_ab=0 gt_ad=1 lt_ae=1\nr3gt=1 r4lt=1\n'` |
| ftlc 0.5.5 | 0 | 0 | 1e900f3ee987311a7445f470536ea712 | `'eq=1 ne=1 szdiff_eq=0\nr1eq=1 r2ne=1 lt_ab=0 gt_ad=1 lt_ae=1\nr3gt=1 r4lt=1\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（1e900f3ee987311a7445f470536ea712）。
