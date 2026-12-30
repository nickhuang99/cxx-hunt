#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::on(std::execution::inline_scheduler{}, std::execution::just(1)); (void)s; printf("ok\n"); }
