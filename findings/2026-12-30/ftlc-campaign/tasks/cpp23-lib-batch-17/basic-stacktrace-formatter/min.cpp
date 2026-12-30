#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::printf("%zu\n", std::format("{}", st).size()); }
