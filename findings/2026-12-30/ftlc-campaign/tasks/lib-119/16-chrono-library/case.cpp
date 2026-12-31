#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto d = 2024y/March/15d; auto tp = sys_days{d} + 12h + 30min;
  std::printf("%d %u %u %lld\n", (int)d.year(), (unsigned)d.month(), (unsigned)d.day(),
     (long long)duration_cast<minutes>(tp.time_since_epoch()).count()); }
