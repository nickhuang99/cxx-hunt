#include <type_traits>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::reference_converts_from_temporary_v<const int&, int>,
                                         (int)std::reference_converts_from_temporary_v<const int&, int&>); }
