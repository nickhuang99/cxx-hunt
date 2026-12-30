#include <memory>
#include <iostream>
#include <compare>
#include <sstream>
#include <type_traits>
int main(){
  auto a = std::make_unique<int>(1);
  auto b = std::make_unique<int>(2);
  std::unique_ptr<int> n;
  // P1614R2: three-way comparison for unique_ptr replaces == != < <= > >=
  std::cout << "lt=" << ((a <=> b) < 0) << ((n <=> a) < 0) << ((a <=> a) == 0) << ((n <=> n) == 0) << "|";
  std::cout << "gt=" << ((b <=> a) > 0) << ((a <=> n) > 0) << "|";
  // C++20 operator<<(ostream&, const unique_ptr&)
  std::ostringstream os;
  os << a;
  std::boolalpha(std::cout);
  std::cout << "shift=" << (os.str().size() > 0) << "|";
  std::cout << "shift_null=" << [&]{ std::ostringstream o2; o2 << n; return o2.str().size() > 0; }() << "|";
  // boundary: compare with nullptr
  std::cout << "null=" << (n == nullptr) << (a != nullptr) << (a == nullptr) << (n != nullptr) << "|";
  // boundary: arrays
  auto arr = std::make_unique<int[]>(3);
  std::cout << "arr=" << (arr != nullptr) << "|";
  // boundary: unique_ptr<int, custom deleter> still comparable with itself
  struct Del { void operator()(int* p) const { delete p; } };
  std::unique_ptr<int, Del> c(new int(5));
  std::unique_ptr<int, Del> d;
  std::cout << "cust=" << ((c <=> d) > 0) << "|";
  std::cout << "\n";
}
