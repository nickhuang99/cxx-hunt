#include <tuple>
int f(int){ return 0; }
int main(){
  auto x = std::apply(f, 42);  // second argument must be tuple-like
  (void)x;
}
