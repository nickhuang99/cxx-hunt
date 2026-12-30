#include <functional>
#include <cstdio>
static int add(int a, int b) { return a + b; }
int main(){
  int k = 10;
  std::function_ref<int(int, int)> f = add;
  std::printf("f=%d\n", f(2, 3));
  std::function_ref<int(int)> g = [&](int x){ return x + k; };
  std::printf("g=%d\n", g(5));
  int arr[3] = {1,2,3};
  std::function_ref<int(int)> h = [&](int i){ return arr[i]; };
  std::printf("h=%d\n", h(2));
  std::function_ref<int(int)> d = g;
  std::printf("d=%d\n", d(7));
}
