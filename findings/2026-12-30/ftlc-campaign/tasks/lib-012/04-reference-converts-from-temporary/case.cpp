#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::reference_converts_from_temporary_v<const double&, int>); }
