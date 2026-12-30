// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <stacktrace>
#include <cstdio>
int main(){ auto st = std::stacktrace::current();
  printf("%d\n", (int)st.empty()); }
