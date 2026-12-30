#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::into_variant(std::execution::just(1, 2.5)); (void)s; printf("ok\n"); }
