#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_stopped(std::execution::just(), []{ return std::execution::just(0); }); (void)s; printf("ok\n"); }
