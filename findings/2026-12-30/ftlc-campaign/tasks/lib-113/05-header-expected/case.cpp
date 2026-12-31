#include <expected>
#include <cstdio>
std::expected<int,int> f(int x){ if(x<0) return std::unexpected(7); return x*2; }
int main(){ auto a=f(4), b=f(-1);
  std::printf("%d %d %d\n", *a, a.has_value(), b.error()); }
