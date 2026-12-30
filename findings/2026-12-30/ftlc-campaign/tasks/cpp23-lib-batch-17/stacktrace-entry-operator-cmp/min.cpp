#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::printf("%d\n", (int)(*st.begin() != std::stacktrace_entry{})); }
