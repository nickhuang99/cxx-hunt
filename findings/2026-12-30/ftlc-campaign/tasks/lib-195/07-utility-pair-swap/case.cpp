#include <utility>
#include <iostream>
int main() {
  std::pair<int, std::string> a(1, "aa"), b(2, "bb");
  a.swap(b);
  std::cout << a.second << b.second << "\n";
  return (a.second == "bb" && b.second == "aa") ? 0 : 1;
}
