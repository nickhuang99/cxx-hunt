#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::stopped_as_error(std::execution::just(5), 42); (void)s; printf("ok\n"); }
