#include <mdspan>
#include <cstdio>
int main(){ int d[6]={1,2,3,4,5,6}; std::mdspan<int, std::dextents<std::size_t,2>> m(d, 2, 3); std::printf("%d\n", m(0,0)); }
