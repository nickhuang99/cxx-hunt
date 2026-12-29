#include <cstdio>
template <class... T> auto mul(T... t) { return (t * ...); }
template <class... T> auto shift(T... t) { return (t << ... << 1); }
template <class... T> bool in(T... t) { return ((t == 3) || ...); }
template <class... T> int idx(T... t) { return (0 + ... + t); }
template <class... T> auto deref(T... t) { return (t + ...); }
int main(){
  std::printf("%d %d %d %d %d\n", mul(1,2,3), shift(1,1), in(1,2,3), idx(), deref(1,2));
  return 0; }
