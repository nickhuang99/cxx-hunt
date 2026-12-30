#include <chrono>
#include <functional>
#include <unordered_set>
#include <cstdio>
int main(){
  using namespace std::chrono;
  auto v1 = weekday_last{weekday{5}}; auto v2 = weekday_last{weekday{2}};
  std::unordered_set<std::chrono::weekday_last> s;
  s.insert(v1); s.insert(v1); s.insert(v2);
  std::printf("size=%zu has=%d\n", s.size(), (int)(s.count(v2)==1));
  std::printf("h=%d\n", (int)(std::hash<std::chrono::weekday_last>{}(v1)==std::hash<std::chrono::weekday_last>{}(v1)));
}
