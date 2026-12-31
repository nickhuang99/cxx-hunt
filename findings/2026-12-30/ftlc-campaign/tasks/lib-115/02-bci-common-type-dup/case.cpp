#include <iterator>
#include <cstdio>
#include <concepts>
int main(){ std::printf("%d\n", (int)std::common_with<std::basic_const_iterator<int*>, int*>); }
