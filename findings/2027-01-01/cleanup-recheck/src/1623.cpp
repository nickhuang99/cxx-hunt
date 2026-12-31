#include <iterator>
#include <functional>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::is_same_v<std::projected_value_t<int*, std::identity>, int>); }
