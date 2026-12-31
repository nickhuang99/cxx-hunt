#include <type_traits>
#include <cstdio>
int main(){ double d = 1.0;
  std::printf("%d %d\n", (int)std::reference_constructs_from_temporary_v<int&&, int>,
                        (int)std::reference_constructs_from_temporary_v<double&&, double&>); (void)d; }
