// N1987: extern template (C++11)
// Why: an explicit instantiation definition in every TU duplicates code and slows
// builds; `extern template` declares that the instantiation is defined elsewhere
// so this TU does not instantiate it ([temp.explicit]).
#include <cstdio>
template<class T> struct Box {
  T v;
  Box(T x) : v(x) { }
  T get() const { return v + 1; }
};
extern template struct Box<int>;         // suppress implicit instantiation here
template struct Box<int>;                // explicit instantiation definition (in this TU)
template<class T> T add(T a, T b) { return a + b; }
extern template int add<int>(int, int);
template int add<int>(int, int);
int main(){
  Box<int> b(41);
  std::printf("%d %d\n", b.get(), add<int>(20, 22));
  return 0;
}
