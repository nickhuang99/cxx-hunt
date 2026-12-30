#include <future>
#include <cctype>
#include <string>
#include <iostream>
int main() {
  std::string s = "Future_Errc";
  struct helper { static std::string low(const std::string& x){ std::string r; for(char c:x) r += (char)std::tolower(c); return r; } };
  std::cout << helper::low(s) << "\n";
  return 0;
}
