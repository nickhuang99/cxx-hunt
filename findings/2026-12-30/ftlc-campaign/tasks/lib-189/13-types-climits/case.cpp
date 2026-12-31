#include <climits>
#include <iostream>
int main() {
  std::cout << LLONG_MAX << " " << (ULLONG_MAX > (unsigned long long)LLONG_MAX) << "\n";
  return LLONG_MAX == 9223372036854775807LL ? 0 : 1;
}
