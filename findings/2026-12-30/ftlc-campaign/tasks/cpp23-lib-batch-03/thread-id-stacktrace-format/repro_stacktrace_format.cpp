// minimal repro: std::format("{}", std::stacktrace) must compile (P2693R1 formatter<basic_stacktrace>)
#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::string s = std::format("{}", st); std::printf("%zu\n", s.size()); }
