#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::just(41, 42); (void)s; printf("ok\n"); }
