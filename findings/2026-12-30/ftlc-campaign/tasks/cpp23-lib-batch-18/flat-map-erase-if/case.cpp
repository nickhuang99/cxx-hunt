// cpp23-lib-batch-18 / std::erase_if(std::flat_map)  [P0429R9]
#include <flat_map>
#include <cstdio>
int main() {
  std::flat_map<int, char> data{{1,'a'},{2,'b'},{3,'c'},{4,'d'},{5,'e'},{4,'f'},{5,'g'}};
  auto show = [](const char* tag, const std::flat_map<int,char>& m) {
    std::printf("%s sz=%zu:", tag, m.size());
    for (const auto& [k,v] : m) std::printf(" {%d, %c}", k, v);
    std::printf("\n");
  };
  show("orig", data);
  const auto n = std::erase_if(data, [](const auto& item) {
    auto const& [k, v] = item; return (k & 1) == 1;
  });
  show("odd", data);
  std::printf("removed=%zu\n", (size_t)n);
  // edge: predicate never true, and erase-all
  auto n0 = std::erase_if(data, [](const auto& item){ return false; });
  auto nall = std::erase_if(data, [](const auto& item){ return true; });
  std::printf("n0=%zu nall=%zu left=%zu\n", (size_t)n0, (size_t)nall, data.size());
}
