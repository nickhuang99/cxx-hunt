#include <stacktrace>
#include <cstdio>
int main(){ std::printf("%d\n", (int)(std::stacktrace::current().size() >= 1)); }
