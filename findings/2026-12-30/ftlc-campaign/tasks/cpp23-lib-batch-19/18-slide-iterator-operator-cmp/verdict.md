# 18-slide-iterator-operator-cmp — 判定: 支持

**特性**：operator==,operator<=> (slide_view::iterator)（C++23）。**paper**：P2442R1。**page**：`ranges/slide view/iterator/operator cmp`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：comparisons of slide_view::iterator; relational/three-way require random_access_range<Base>
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | eeb953018eed24e21ac7fcbabe50569f | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1~` |
| clang 23.1.7 | 0 | 0 | eeb953018eed24e21ac7fcbabe50569f | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1~` |
| ftlc 0.5.5 | 0 | 0 | eeb953018eed24e21ac7fcbabe50569f | `eq=0 ne=1 lt=1 gt=1 le=1 ge=0~cmp=-1~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 eeb953018eed24e21ac7fcbabe50569f）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**判定：支持**
