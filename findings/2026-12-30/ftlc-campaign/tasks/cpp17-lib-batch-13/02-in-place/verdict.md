# 02-in-place — 支持

**Feature**: utility/in place (utility/in place)
**Paper**: P0032R3

## 为什么引入（why）
P0032R3：std::any/optional/variant 的 in_place 标签族（in_place_t / in_place_type_t<T> / in_place_index_t<I>），用于直接原位构造、绕过临时对象。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/in_place.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 edc64484d229 |
| neg1.cpp | 1 | 1 | 1 | same(拒) |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。
