// P2446R2 views::as_rvalue
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> v{"alpha","beta"};
  std::vector<std::string> out;
  for (auto&& s : v | std::views::as_rvalue) out.push_back(std::move(s));
  printf("n=%zu out0=%s moved0=%d\n", out.size(), out[0].c_str(), (int)v[0].empty());
  auto r = v | std::views::as_rvalue;
  auto it = r.begin();
  printf("rvalue_ref=%d\n", (int)std::is_rvalue_reference_v<decltype(*it)>);
  return 0;
}
