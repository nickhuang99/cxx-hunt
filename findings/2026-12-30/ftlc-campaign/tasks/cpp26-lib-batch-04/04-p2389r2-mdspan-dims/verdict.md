# 04-p2389r2-mdspan-dims — 判定: 支持

**特性**：P2389R2 std::dims for std::mdspan（C++26）
**为什么引入**：新增别名模板 `dims<Rank, IndexType=size_t> = dextents<IndexType, Rank>`（参数顺序与 dextents 相反），mdspan 构造更自然。
**规范 / 文档**：cppreference local: en/cpp/container/mdspan.html（`extents::dims (C++26)`）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/mdspan.syn.html（`template<size_t Rank, class IndexType = size_t> using dims = see below;`）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`static_assert(is_same_v<dims<2>, dextents<size_t,2>>)`、`dims<2,int>`、`mdspan<int, dims<2>> m(a,2,3)`、`m[1,2]`、`dims<1>::rank()`。**gcc cc=0 输出 `2 3 6 1`（md5 509a887ba6ec84f7ccbf66b696966493）；ftlc cc=0 同输出同 md5**；clang23 + /usr/include/c++/11 cc=1（`mdspan` 文件不存在），clangctl(gcc16 headers) cc=0 同 md5。
- **边界**：`mdspan<int,dims<2>> m(a,2,3)` 传 2 个整数 → 三方都拒（dims 是动态 extent，构造需 2 个动态 extent 值？实测 gcc/ftlc 都接受 2,3）——即正例本身已过。
- **FTM**：`__cpp_lib_mdspan` ftlc 未定义、gcc 202406L（#701 家族）。
- **判定依据**：gcc=ftlc 一致 → 支持。

**判定：支持**
