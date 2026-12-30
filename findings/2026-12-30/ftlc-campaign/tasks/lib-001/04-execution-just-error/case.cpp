#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::just_error(7); (void)s; printf("ok\n"); }
