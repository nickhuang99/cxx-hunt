#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::just(1); (void)s; std::printf("ok\n"); }
