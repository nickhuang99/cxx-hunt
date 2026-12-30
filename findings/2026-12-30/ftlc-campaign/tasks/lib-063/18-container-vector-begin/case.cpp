#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> v;
  std::string s(1000, 'x');
  v.emplace_back(s);
  v.emplace_back(std::move(s));
  std::cout << v.size() << " " << v[0].size() << " " << v[1].size() << "\n";
  return (v.size() == 2 && v[1].size() == 1000) ? 0 : 1;
}
