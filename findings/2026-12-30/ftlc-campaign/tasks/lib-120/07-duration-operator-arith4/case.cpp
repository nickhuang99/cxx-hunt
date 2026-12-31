#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = seconds{10} + seconds{5}; auto b = a * 2; auto c = b / 3; auto r = b % seconds{7};
  std::printf("%lld %lld %lld %lld\n", (long long)a.count(), (long long)b.count(), (long long)c.count(), (long long)r.count()); }
