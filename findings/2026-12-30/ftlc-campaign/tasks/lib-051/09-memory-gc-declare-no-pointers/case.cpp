#include <memory>
#include <iostream>
int main() {
  int a[3] = {1,2,3};
  std::declare_no_pointers(reinterpret_cast<char*>(a), sizeof(a));
  std::cout << a[0] << "\n";
  return 0;
}
