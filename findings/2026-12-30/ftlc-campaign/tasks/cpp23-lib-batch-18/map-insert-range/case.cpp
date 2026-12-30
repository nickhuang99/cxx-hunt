// cpp23-lib-batch-18 / map::insert_range  [P1206R7]
#include <map>
#include <utility>
#include <vector>
#include <list>
#include <cstdio>
void println(const char* tag, const std::map<int,int>& c) {
  std::printf("%s sz=%zu:", tag, c.size());
  for (const auto& [k,v] : c) std::printf(" {%d,%d}", k, v);
  std::printf("\n");
}
int main() {
  auto container = std::map{std::pair{1,11}, std::pair{3,33}, std::pair{2,22}, std::pair{4,44}};
  const auto rg = {std::pair{-1,-11}, std::pair{3,-33}, std::pair{-2,-22}};
  container.insert_range(rg);                 // key 3 already present -> old value kept
  println("after", container);
  std::vector<std::pair<int,int>> v{{0,0},{1,99}};
  container.insert_range(v);
  std::list<std::pair<int,int>> l{{7,7},{8,8}};
  container.insert_range(l);
  std::vector<std::pair<int,int>> empty;
  container.insert_range(empty);
  println("all", container);
  std::printf("at3=%d at1=%d\n", container.at(3), container.at(1));
}
