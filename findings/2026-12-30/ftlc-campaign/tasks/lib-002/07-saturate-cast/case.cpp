#include <numeric>
#include <cstdio>
int main(){ printf("%d %u %d\n", std::saturate_cast<int>(300.0), std::saturate_cast<unsigned>(-5), std::saturate_cast<signed char>(1000)); }
