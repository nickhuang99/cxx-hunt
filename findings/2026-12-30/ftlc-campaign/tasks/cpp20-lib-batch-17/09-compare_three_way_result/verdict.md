# 09-compare_three_way_result — compare_three_way_result (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：compare_three_way_result · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/compare_three_way_result`
- **为什么引入**：萃取 T<=>U 的返回类型，使泛型代码能写出 compare_three_way_result_t<T,U> 作为中间返回类型。
- **用例** (`case.cpp`)：int/string/int&/const int&/W(weak)/P(partial) 的 result_t static_assert；无 <=> 的 No 用 detection idiom 断言无 ::type 且运行期打印 1；neg_no_spaceship.cpp 与 repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 007ceec46f28cf79f373ba197e503836 一致。neg_no_spaceship.cpp 与 repro_min.cpp（`using T = compare_three_way_result_t<NoSuch>;` + sizeof）：gcc/clang cc=1，ftlc cc=0（T 是 sizeof=1 的占位类型）→ DIFF。
- **注**：注意：非别名形式 `compare_three_way_result<NoSuch>::type` ftlc 正确拒绝；只有 `_t` 别名模板越权。与 open #1306（tuple_element_t 同类）同族，issue-draft 建议评论 #1306 或新报。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
