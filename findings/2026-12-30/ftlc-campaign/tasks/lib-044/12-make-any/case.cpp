// std::make_any (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any/make_any.html
#include <any>
#include <string>
#include <cstdio>
int main(){ std::any a = std::make_any<std::string>(3, 'x');
  printf("%s %d\n", std::any_cast<std::string>(a).c_str(), (int)(std::any_cast<std::string*>(&a) != nullptr)); return 0; }
