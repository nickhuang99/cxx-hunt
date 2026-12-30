#include <chrono>
#include <functional>
#include <unordered_set>
#include <cstdio>
int main(){
  using namespace std::chrono;
  auto v1 = month{11}/weekday_indexed{weekday{4},2}; auto v2 = month{3}/weekday_indexed{weekday{1},1};
  std::unordered_set<std::chrono::month_weekday> s;
  s.insert(v1); s.insert(v1); s.insert(v2);
  std::printf("size=%zu has=%d\n", s.size(), (int)(s.count(v2)==1));
  std::printf("h=%d\n", (int)(std::hash<std::chrono::month_weekday>{}(v1)==std::hash<std::chrono::month_weekday>{}(v1)));
}
