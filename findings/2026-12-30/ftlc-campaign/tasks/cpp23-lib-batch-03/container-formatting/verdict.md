# container-formatting — 判定: 支持

**特性**：P2585R1 | container/range-default-formatter for map/set/vector<char>。**paper**：P2585R1。
**为什么引入 / 规范**：read: cppreference cpp/utility/format/range_formatter + cpp/utility/format/formatter; why: containers format as ranges by default ({k: v} for map, {..} for set). 3-way cc=0 md5 44c11a2cb3fe1ceae751aef8d40ba63b: m=[{1: 2, 3: 4}] s=[{5, 6}] v=[['a', 'b']].

**case.cpp**：container-formatting/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 44c11a2cb3fe1ceae751aef8d40ba63b |
| clang 23.1.7 | 0 | 0 | 44c11a2cb3fe1ceae751aef8d40ba63b |
| ftlc 0.5.5 | 0 | 0 | 44c11a2cb3fe1ceae751aef8d40ba63b |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
