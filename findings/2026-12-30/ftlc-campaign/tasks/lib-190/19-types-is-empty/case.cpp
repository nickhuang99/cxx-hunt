#include <type_traits>
#include <iostream>
struct Empty {};
struct NotEmpty { int x; };
struct AlsoEmpty : Empty {};
int main() {
  std::cout << std::is_empty<Empty>::value << std::is_empty<NotEmpty>::value << std::is_empty<AlsoEmpty>::value << "\n";
  return (std::is_empty<Empty>::value && !std::is_empty<NotEmpty>::value) ? 0 : 1;
}
