// P0036R0: Unary fold expressions and empty parameter packs (C++17)
// [expr.prim.fold]: with a pack expansion of length zero, the unary && fold is true,
// the unary || fold is false, the unary , fold is void().
// cppreference: language/fold.html
#include <cstdio>
template<class... Ts> bool all_and(Ts... ts){ return (... && ts); }
template<class... Ts> bool any_or(Ts... ts){ return (... || ts); }
template<class... Ts> void ignore(Ts... ts){ (void)((... , ts)); }
template<class... Ts> bool right_and(Ts... ts){ return (ts && ...); }
template<class... Ts> bool right_or(Ts... ts){ return (ts || ...); }
int main(){
  int r = 0;
  if(!all_and()) r |= 1;            // empty && -> true
  if(any_or()) r |= 2;              // empty || -> false
  ignore();                         // empty comma -> void
  if(!right_and()) r |= 4;
  if(right_or()) r |= 8;
  if(!all_and(true, true)) r |= 16;
  if(all_and(true, false)) r |= 32;
  if(!any_or(false, true)) r |= 64;
  std::printf("r=%d\n", r);
  return r;
}
