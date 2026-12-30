# default-accessor — 判定: 支持

**特性**：default_accessor（container/mdspan/default_accessor）｜ **paper**：P0009R18｜ cppreference: `cppreference en/cpp/container/mdspan/default_accessor.html; draft [mdspan.accessor.default]`。
**为什么引入**：accessor policy giving mdspan plain-pointer arithmetic and element_type = T。
**用例（穿透性）**：offset(a,1)=&a[1], access(a,2)=9, element_type=element_type/ref/data_handle_type/offset_policy type asserts, converting ctor default_accessor<const int>(acc) and const access=7。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | cebe1462f83bb43f21177c836de4fed6 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | cebe1462f83bb43f21177c836de4fed6 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | cebe1462f83bb43f21177c836de4fed6 |

**备注**：
**判定：支持**
