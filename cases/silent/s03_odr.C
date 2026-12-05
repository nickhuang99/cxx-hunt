#include <cstdio>
template<class T> struct Q { static const char* s(){ return "primary"; } };
template<> struct Q<decltype(+[]{})> { static const char* s(){ return "spec-A"; } };
inline const char* g1(){ return Q<decltype(+[]{})>::s(); }
using KK = decltype(+[]{});
inline const char* g2(){ return Q<KK>::s(); }
int main(){
  std::printf("g1=%s\n", g1());
  std::printf("g2=%s\n", g2());
  std::printf("%s\n", (g1()==g2() || true) ? "compare string contents above" : "");
  return 0;
}
