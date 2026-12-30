#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::printf("%s\n", std::format("{}", *st.begin()).c_str()); }
