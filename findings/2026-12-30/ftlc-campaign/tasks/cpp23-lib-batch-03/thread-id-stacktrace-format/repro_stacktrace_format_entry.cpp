// minimal repro: std::format("{}", std::stacktrace_entry) via formatter<stacktrace_entry> (P2693R1)
#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::string s = std::format("{}", *st.begin()); std::printf("%s\n", s.c_str()); }
