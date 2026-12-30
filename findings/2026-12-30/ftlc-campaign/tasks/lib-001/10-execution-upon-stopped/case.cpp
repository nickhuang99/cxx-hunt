#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::upon_stopped(std::execution::just(), []{ printf("stopped\n"); }); (void)s; printf("ok\n"); }
