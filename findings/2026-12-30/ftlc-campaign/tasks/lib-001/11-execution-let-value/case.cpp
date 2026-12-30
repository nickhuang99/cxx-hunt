#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_value(std::execution::just(3), [](int x){ return std::execution::just(x*2); }); (void)s; printf("ok\n"); }
