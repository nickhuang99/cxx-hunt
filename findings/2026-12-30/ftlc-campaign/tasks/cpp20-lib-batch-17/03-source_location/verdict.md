# 03-source_location — source_location (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：支持**
- **feature**：source_location · **paper**：P1208R6 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/source_location`
- **为什么引入**：让函数以默认实参捕获调用点的文件名/行/列/函数名，取代 __FILE__/__LINE__ 宏，且可跨模板与 consteval 传播。
- **用例** (`case.cpp`)：cppreference 日志例子变体：log(msg, loc = current())；main 内 current() 的 line/column/file_name/function_name；consteval 转发；模板 static 成员默认实参；默认构造 + 拷贝；neg_default_arg_non_return.cpp 验证默认实参的行号随调用点递增。
- **实测**：三方 cc=0，run_rc=0，md5 db429b919c28761d835405d3fa84ffa8 一致（line=17, a|line=22, b|line=23, fn_suffix=int main(), consteval_line/template_line=1）。neg 文件同输出 `1|` (md5 b026324c6904b2a9cb4b88d6d61c81d1)。
- **注**：与 cpp20-lib-batch-04/16 的 P1208R6 结论一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
