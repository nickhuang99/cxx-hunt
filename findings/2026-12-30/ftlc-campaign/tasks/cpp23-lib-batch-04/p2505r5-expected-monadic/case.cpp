#include <expected>
#include <type_traits>
#include <cstdio>
// P2505R5: monadic operations for std::expected (and_then/or_else/transform/transform_error)
std::expected<int,int> f(int x){ if (x>0) return x; return std::unexpected(-1); }
std::expected<int,int> g(int v){ return v*2; }
int main(){
  auto a = f(5).and_then(g).transform([](int v){return v+1;});
  auto b = f(-1).or_else([](int){ return std::expected<int,int>(0); });
  auto c = f(-1).transform_error([](int e){ return e-10; });
  std::printf("%d %d %d %d %d\n", *a, *b, c.error(), f(0).has_value(), (int)std::is_same_v<decltype(a), std::expected<int,int>>);
}
