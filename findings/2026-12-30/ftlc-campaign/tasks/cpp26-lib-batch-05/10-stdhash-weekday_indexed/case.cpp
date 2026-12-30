#include <chrono>
#include <functional>
#include <unordered_set>
#include <cstdio>
int main(){
  using namespace std::chrono;
  auto v1 = weekday_indexed{weekday{2},3}; auto v2 = weekday_indexed{weekday{5},1};
  std::unordered_set<std::chrono::weekday_indexed> s;
  s.insert(v1); s.insert(v1); s.insert(v2);
  std::printf("size=%zu has=%d\n", s.size(), (int)(s.count(v2)==1));
  std::printf("h=%d\n", (int)(std::hash<std::chrono::weekday_indexed>{}(v1)==std::hash<std::chrono::weekday_indexed>{}(v1)));
}
