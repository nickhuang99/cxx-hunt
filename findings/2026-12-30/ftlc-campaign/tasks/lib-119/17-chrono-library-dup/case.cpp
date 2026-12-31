#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  milliseconds ms = 1500ms; auto s = duration_cast<seconds>(ms);
  std::printf("%lld %lld\n", (long long)ms.count(), (long long)s.count()); }
