#include <chrono>
#include <cstdio>
using namespace std::literals::chrono_literals;
int main(){ auto x = operator""h(4); std::printf("%zu %.1Lf\n", sizeof(x), (long double)x.count()); }
