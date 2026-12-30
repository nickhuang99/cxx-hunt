# 10-c-str — 支持

**Feature**: basic_string::c_str — N3921 / P0220R1
**Why introduced**: c_str() 返回指向以 NUL 结尾的底层字符数组的指针，是把 std::string 交给 C API 的唯一合法通道；标准要求 c_str()[size()]=='\0'，且 C++11 起 c_str()==data()。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/c_str.html

## 穿透性用例 (case.cpp + probes)
- c_str()[size()]=='\0' 且 strcmp 相等，c_str()==data()
- 追加内容后 c_str() 返回更新后的串，strlen==size
- 内嵌 NUL 串: size=3 但 strlen(c_str())=1，且 c_str()[3]=='\0'
- 空串: c_str()!=nullptr 且 c_str()[0]=='\0'（C++11 保证）
- const string 的 const char* 读取
- clear() 后 c_str()[0]=='\0'

## 三方结果 (-std=c++17 -O0)
| case file | gcc_cc / clang_cc / ftlc_cc (+ run) / same_out |
|---|---|
| case.cpp | gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=`b88e22c189a2498a6b5fe35cda7e7448` |

Full per-case stdout and first error lines: `result.txt`. Reproduce: `cmd.txt`.

**Verdict: 支持** — NUL 终止/指针同一性/内嵌 NUL/空串/const/clear 六项，三方 md5 一致。
