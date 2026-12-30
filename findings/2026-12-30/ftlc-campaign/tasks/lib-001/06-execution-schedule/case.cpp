#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::schedule(std::execution::inline_scheduler{}); (void)s; printf("ok\n"); }
