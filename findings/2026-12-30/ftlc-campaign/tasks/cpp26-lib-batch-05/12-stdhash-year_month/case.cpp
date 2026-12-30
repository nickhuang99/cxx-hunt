#include <chrono>
#include <functional>
#include <unordered_set>
#include <cstdio>
int main(){
  using namespace std::chrono;
  auto v1 = year{2026}/month{12}; auto v2 = year{1999}/month{4};
  std::unordered_set<std::chrono::year_month> s;
  s.insert(v1); s.insert(v1); s.insert(v2);
  std::printf("size=%zu has=%d\n", s.size(), (int)(s.count(v2)==1));
  std::printf("h=%d\n", (int)(std::hash<std::chrono::year_month>{}(v1)==std::hash<std::chrono::year_month>{}(v1)));
}
