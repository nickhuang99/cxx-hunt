#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::reference_constructs_from_temporary_v<const int&, int>,
   (int)std::reference_constructs_from_temporary_v<int&, int>); }
