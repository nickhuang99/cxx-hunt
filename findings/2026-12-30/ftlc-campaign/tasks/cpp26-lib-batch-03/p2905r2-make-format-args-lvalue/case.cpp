#include <format>
#include <string>
#include <cstdio>
// P2905R2: make_format_args accepts only lvalue references (was forwarding references)
int main() {
  int x = 7; std::string name = "ftlc";
  auto store = std::make_format_args(x, name);
  std::string out = std::vformat("{}:{}", store);
  printf("%s\n", out.c_str());
  std::string dir = std::format("{} {}", x, name);
  printf("%s\n", dir.c_str());
  auto wstore = std::make_wformat_args(x);       // wformat variant
  std::wstring ws = std::vformat(L"{}", wstore);
  printf("%d\n", (int)ws.size());
  return 0;
}
