#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::read_env(std::execution::get_scheduler); (void)s; printf("ok\n"); }
