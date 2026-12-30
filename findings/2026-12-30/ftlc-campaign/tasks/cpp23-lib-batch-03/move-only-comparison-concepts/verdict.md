# move-only-comparison-concepts — 判定: 支持

**特性**：P2404R3 | equality_comparable/totally_ordered/three_way_comparable for move-only。**paper**：P2404R3。
**为什么引入 / 规范**：read: cppreference cpp/concepts/equality_comparable + totally_ordered + three_way_comparable; why: comparison concepts should accept move-only types (require const-lvalue comparison, not copy). static_assert equality_comparable/totally_ordered/three_way_comparable on move-only struct with defaulted == / <=> : 3-way cc=0 md5 8a1bb4391b297b3cd42e596f7126211e; OnlyEq is equality_comparable but !totally_ordered.

**case.cpp**：move-only-comparison-concepts/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 8a1bb4391b297b3cd42e596f7126211e |
| clang 23.1.7 | 0 | 0 | 8a1bb4391b297b3cd42e596f7126211e |
| ftlc 0.5.5 | 0 | 0 | 8a1bb4391b297b3cd42e596f7126211e |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
