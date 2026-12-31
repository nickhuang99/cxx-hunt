#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::istringstream in("01h 30min");
  std::chrono::minutes m{};
  std::chrono::from_stream(in, "%Hh %Mmin", m);
  std::printf("%lld\n", (long long)m.count());
  std::istringstream j("42");
  std::chrono::seconds sec{}; std::chrono::from_stream(j, "%S", sec);
  std::printf("%lld\n", (long long)sec.count()); }
