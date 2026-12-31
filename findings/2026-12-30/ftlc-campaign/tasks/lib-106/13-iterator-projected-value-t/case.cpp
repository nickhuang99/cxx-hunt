#include <iterator>
#include <cstdio>
int main(){ std::projected_value_t<int*, std::identity> x{}; (void)x; std::printf("ok\n"); }
