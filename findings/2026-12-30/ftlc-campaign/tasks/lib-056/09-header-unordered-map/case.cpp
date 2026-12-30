#include <unordered_map>
#include <string>
#include <iostream>
int main() {
  std::unordered_map<std::string, int> m{{"a", 1}};
  m["b"] = 2;
  m.insert(std::make_pair("c", 3));
  m.erase("a");
  std::cout << m.size() << " " << m["b"] << " " << m.count("a") << "\n";
  return (m.size() == 2 && m["b"] == 2 && m.count("a") == 0) ? 0 : 1;
}
