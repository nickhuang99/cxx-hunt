// probe: optional swap/hash, converting ctor, bad_optional_access hierarchy
#include <optional>
#include <string>
#include <functional>
#include <exception>
#include <cstdio>
int main(){
  std::optional<int> o = 5;
  std::printf("%d %d %d\n", (int)(o == 5), (int)(o < 6), (int)(std::optional<int>(std::nullopt) == std::nullopt));
  std::printf("%d\n", (int)(std::hash<std::optional<int>>{}(o) != 0));
  std::optional<long> l = std::optional<int>(3);
  std::printf("%ld\n", *l);
  std::optional<int> c(5), d(6);
  swap(c, d);
  std::printf("%d %d\n", *c, *d);
  std::optional<std::string> os = std::string("x");
  std::printf("%d\n", (int)(os == "x"));
  try { throw std::bad_optional_access(); } catch (const std::exception&) { std::printf("caught-std-exception\n"); }
  return 0;
}
