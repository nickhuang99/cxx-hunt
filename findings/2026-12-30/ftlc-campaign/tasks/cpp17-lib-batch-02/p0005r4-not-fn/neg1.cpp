#include <functional>
int main(){
  auto x = std::not_fn();  // not_fn requires exactly one argument
  (void)x;
}
