// supplementary probe: P2438R2 && overload of basic_string::substr taken as pointer-to-member
#include <string>
#include <cstdio>
int main(){
  using S = std::string;
  using Sig = S (S::*)(S::size_type, S::size_type) &&;
  Sig p = static_cast<Sig>(&S::substr);
  S s = "abcdef";
  S r = (std::move(s).*p)(1, 3);
  std::printf("r=[%s]\n", r.c_str());
  return 0;
}
