#include <chrono>
#include <functional>
#include <unordered_set>
#include <cstdio>
int main(){
  using namespace std::chrono;
  auto v1 = month{12}/day{30}; auto v2 = month{2}/day{28};
  std::unordered_set<std::chrono::month_day> s;
  s.insert(v1); s.insert(v1); s.insert(v2);
  std::printf("size=%zu has=%d\n", s.size(), (int)(s.count(v2)==1));
  std::printf("h=%d\n", (int)(std::hash<std::chrono::month_day>{}(v1)==std::hash<std::chrono::month_day>{}(v1)));
}
