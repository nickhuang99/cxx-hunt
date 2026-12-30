// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <type_traits>
#include <cstdio>
struct A{}; struct B : virtual A{}; struct C : A{};
int main(){ printf("%d %d %d\n", (int)std::is_virtual_base_of<A,B>::value,
  (int)std::is_virtual_base_of<A,C>::value, (int)std::is_virtual_base_of<int,int>::value); }
