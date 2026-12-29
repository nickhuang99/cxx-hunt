// N4268: Allow constant evaluation for all non-type template arguments (C++17)
// [temp.arg.nontype] (C++17): a constant template argument of reference/pointer type may name
// an array (array-to-pointer + qualification conversion), an array element, etc.
// cppreference: language/template_parameters.html  (the C++17 example block:
//   template<const int *pci> struct X; int ai[10]; X<ai> xi;
//   template<const Y& b> struct Z; Y y; Z<y> z;
//   template<int (&pa)[5]> struct W; int b[5]; W<b> w;)
#include <cstdio>
int ai[10] = {0,1,2,3,4,5,6,7,8,9};
template<const int* pci> struct X { static int get(){ return *pci; } };
struct Y { int v; };
template<const Y& b> struct Z { static int get(){ return b.v; } };
template<int (&pa)[5]> struct W { static int get(){ return pa[4]; } };
int b[5] = {1,2,3,4,5};
Y y{42};
template<int (Y::*pm)> struct PM { static int get(Y& o){ return o.*pm; } };
int main(){
  std::printf("%d %d %d %d\n", X<ai>::get(), Z<y>::get(), W<b>::get(), PM<&Y::v>::get(y));
  return 0;
}
