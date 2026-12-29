# p2460r2-wchar-t — 判定: 支持

**特性**：P2460R2「Relax requirements on wchar_t to match existing practices」（DR98，C++23）。**为什么引入**：C++98 要求 wchar_t 能表示受支持 locale 中最大扩展字符集的每一个不同码值；实践中 wchar_t 宽度因平台不一（16/32 位），该要求不现实。P2460R2 移除该要求，改为由 wide literal encoding 决定（cppreference `language/types.html` DR 表：`P2460R2 C++98 wchar_t was required to be able to represent distinct codes... → not required`；ISO 草案 `basic.types.general.html` 的 P2460R2 DR 行）。
本机三方一致：`sizeof(wchar_t)=4`，带符号，`L'猫'`、`L'é'`、`L"wïde"` 均能表示。
**正例 case.cpp**（static_assert(sizeof(wchar_t)>=2) + wchar_t 字面量/宽字符串）：三方 cc=0，输出相同 `sizeof=4 signed=1 a=1 b=233 len=4`（md5 23e270a6ad00765a57a9c5767c3ed16f）。
**判定：支持**。（DR 是放宽要求，无可拒式样；已编译运行正例三方一致。）
