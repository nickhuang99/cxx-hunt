#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::stopped_as_optional(std::execution::just(5)); (void)s; printf("ok\n"); }
