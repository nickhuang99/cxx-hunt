#include <utility>
#include <iostream>
#include <string>
int main() {
  std::string a("hello");
  std::string b = std::move(a);
  std::cout << b << " " << b.size() << "\n";
  return b == "hello" ? 0 : 1;
}
