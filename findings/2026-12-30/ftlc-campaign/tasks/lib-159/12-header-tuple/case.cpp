#include <tuple>
#include <cstdio>
int main(){ auto t = std::make_tuple(1, 'c', 2.5); std::printf("%d %c %.1f\n", std::get<0>(t), std::get<1>(t), std::get<2>(t)); }
