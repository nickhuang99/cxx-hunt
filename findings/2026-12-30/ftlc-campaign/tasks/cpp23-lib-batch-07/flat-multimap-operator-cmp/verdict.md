# flat-multimap-operator-cmp — 判定: 支持

**特性**：operator==operator（container/flat_multimap/operator_cmp）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_multimap/operator_cmp.html; draft [flat.multimap] cmp operators`。
**为什么引入**：comparison operators (== and <=>) for flat_multimap (lexicographic over the underlying containers)。
**用例（穿透性）**：a==b, a!=c, a<c, a>c, a<=b, a>=b, (a <=> b) == 0 — with 3 pairs {{1,10},{1,11},{2,20}} vs {{1,10},{1,12},{2,20}}。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 81cf7c629189cf5d1efbcd3907fa160a |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 81cf7c629189cf5d1efbcd3907fa160a |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 81cf7c629189cf5d1efbcd3907fa160a |

**备注**：
**判定：支持**
