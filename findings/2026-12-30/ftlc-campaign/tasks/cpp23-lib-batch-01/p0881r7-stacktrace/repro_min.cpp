// minimal DIFF repro: stacktrace is a stub (size 0) in ftlc, real (size>=1) in gcc/clang
#include <stacktrace>
#include <cstdio>
int main() { std::printf("%d\n", (int)(std::stacktrace::current().size() >= 1)); }
