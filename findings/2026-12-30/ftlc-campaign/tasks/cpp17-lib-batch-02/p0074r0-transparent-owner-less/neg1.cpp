#include <memory>
int main(){
  std::owner_less<> ol;
  std::shared_ptr<int> p;
  bool b = ol(p, 1);  // int is not a shared_ptr/weak_ptr
  (void)b;
}
