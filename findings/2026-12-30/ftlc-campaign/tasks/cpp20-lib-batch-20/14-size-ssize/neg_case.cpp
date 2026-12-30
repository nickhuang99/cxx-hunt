#include <iterator>
int main(){
  int* p = nullptr;
  // negative: std::size on a pointer has no overload
  auto n = std::size(p);
  return (int)n;
}
