#include <concepts>
#include <cstdio>
struct Full { int v;
  friend bool operator==(Full a, Full b) { return a.v == b.v; }
  friend bool operator!=(Full a, Full b) { return !(a == b); }
  friend bool operator<(Full a, Full b) { return a.v < b.v; }
  friend bool operator>(Full a, Full b) { return b < a; }
  friend bool operator<=(Full a, Full b) { return !(b < a); }
  friend bool operator>=(Full a, Full b) { return !(a < b); } };
struct OnlyLt { int v; friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; } };
int main(){
  printf("%d %d %d\n", (int)std::totally_ordered<Full>, (int)std::totally_ordered<int>,
         (int)std::totally_ordered<OnlyLt>);
}
