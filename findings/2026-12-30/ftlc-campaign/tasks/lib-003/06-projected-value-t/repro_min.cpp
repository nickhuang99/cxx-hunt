// minimal repro
#include <iterator>
#include <functional>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same_v<std::projected_value_t<int*, std::identity>, int>); }
