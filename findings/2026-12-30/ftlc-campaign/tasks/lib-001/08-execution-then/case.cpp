#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::then(std::execution::just(1), [](int x){ return x + 1; }); (void)s; printf("ok\n"); }
