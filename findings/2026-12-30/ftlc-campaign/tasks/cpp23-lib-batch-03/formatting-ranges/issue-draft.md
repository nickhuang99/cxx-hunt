# Issue draft — P2286R8 Formatting Ranges: ftlc accepts ill-formed range-type specs (`{:?}` and `{:m}` on std::vector)

**状态**：草稿（HP 复核后才提）。**查重**：2026-12-30 已查 GitHub（rysana-os/ftlc），未见重复。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7 对照。
**类别**：std library / <format> range_formatter parse（应拒绝的格式串被接受）。

## 最小复现

`repro_invalid_range_type_q.cpp`（range-type `?` 未跟 `s`）：

```cpp
#include <format>
#include <vector>
#include <cstdio>
int main(){ std::printf("[%s]\n", std::format("{:?}", std::vector<int>{1,2}).c_str()); }
```

`repro_invalid_range_type_m.cpp`（range-type `m` 用在 std::vector 上）：

```cpp
#include <format>
#include <vector>
#include <cstdio>
int main(){ std::printf("[%s]\n", std::format("{:m}", std::vector<int>{1,2}).c_str()); }
```

## 实测（均 -std=c++23 -O0）

| 编译器 | repro_invalid_range_type_q | repro_invalid_range_type_m |
|---|---|---|
| gcc 16.2.0 | cc=1（consteval 失败：`'?' is allowed only in combination with 's'`） | cc=1（consteval 失败：`'m'` 要求 pair/tuple<2>） |
| clang 23.1.7（gcc16 头） | cc=1（同上） | cc=1（同上） |
| ftlc 0.5.5 | **cc=0，运行输出 `[[1, 2]]`** | **cc=0，运行输出 `[[1, 2]]`** |

正例 3 方一致：`{}` / `{:n}` / `{:s}` / `{:?s}` / `{:::X}` / `{:n:_^4}` 在 vector/array 上输出与 gcc/clang 逐字节一致（见 case.cpp / result.txt，md5 `85eb0f5df8484625ee34d90405ebe282`）。

## 规范依据

- 本地 ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/format.range.formatter.html`
  [format.range.formatter]/2：`range-type : m s ?s`；Table 115 (`[tab:formatter.range.type]`)：
  `m` 的 Requirements = "T shall be either a specialization of pair or a specialization of tuple such that
  tuple_size_v<T> is 2"；`s`/`?s` 的 Requirements = "T shall be charT"，"If the range-type is s or ?s, then
  there shall be no n option and no range-underlying-spec"。
- 本地 cppreference `cpp/utility/format/range_formatter.html`（同一张表，format-spec 解析期间应以编译期错误拒绝）。
- 同源相关已有 issue：#995（std::format 接受 runtime format strings / invalid nested argument IDs — parse 校验缺口）、#735（nested specs 被忽略）——本条是 range-type 枚举 `?`/`m` 的前置条件校验缺失，不是两者之一。

## 期望

两段代码在 `std::format` 的 consteval 格式串校验阶段即应拒绝（与 gcc/clang 一致）；ftlc 目前当作普通 range 格式输出 `[1, 2]`。
