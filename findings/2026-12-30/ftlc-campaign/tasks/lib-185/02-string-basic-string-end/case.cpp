#include <string>
#include <iostream>
int main() {
  std::string s("hello");
  std::string::iterator e = s.end();
  std::cout << (e - s.begin()) << " " << *(e - 1) << "\n";
  return (e - s.begin() == 5 && *(e - 1) == 'o') ? 0 : 1;
}
