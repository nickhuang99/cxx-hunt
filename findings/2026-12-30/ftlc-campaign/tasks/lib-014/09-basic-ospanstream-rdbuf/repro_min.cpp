// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <spanstream>
#include <cstdio>
int main(){ char a[16] = {};
  std::ospanstream os(std::span<char>(a, 16));
  std::spanbuf* p = os.rdbuf();
  os << "buf";
  printf("np=%d n=%zu [%.4s] noex=%d\n", (int)(p != nullptr), p->span().size(), a, (int)noexcept(os.rdbuf())); }
