// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <random>
#include <sstream>
#include <cstdio>
int main(){ std::philox4x32 a(42); std::ostringstream os; os << a;
  std::philox4x32 b(1); std::istringstream is(os.str()); is >> b;
  printf("%d\n", (int)(a == b)); }
