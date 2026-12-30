// probe: member pointer, function type, const char*, bool
#include <type_traits>
#include <cstdio>
struct F { int operator()(int); };
template <class T> void show(const char* n) { std::printf("%s %d\n", n, (int)std::has_unique_object_representations<T>::value); }
int main(){
  show<int F::*>("int F::*");
  show<void()>("void()");
  show<const char*>("const char*");
  show<bool>("bool");
  return 0;
}
