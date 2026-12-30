// utility/functional/bad function call — std::bad_function_call thrown by empty std::function (C++11 [func.wrap.func])
#include <functional>
#include <cstdio>
#include <exception>
int main(){
  std::function<int(int)> f;
  std::printf("empty=%d\n", (int)!f);
  try { f(1); std::printf("no-throw\n"); }
  catch(const std::bad_function_call& e){ std::printf("caught=%s\n", e.what()); }
  try { std::function<void()> g; g(); }
  catch(const std::bad_function_call&){ std::printf("caught2=1\n"); }
  return 0;
}
