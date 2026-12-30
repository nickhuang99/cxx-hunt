// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  using T = sys_time<seconds>;
  std::unordered_set<T> s;
  s.insert(T{seconds{10}}); s.insert(T{seconds{10}}); s.insert(T{seconds{11}});
  printf("n=%zu\n", s.size()); }
