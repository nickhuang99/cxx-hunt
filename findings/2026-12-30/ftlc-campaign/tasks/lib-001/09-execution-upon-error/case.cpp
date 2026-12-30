#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::upon_error(std::execution::just_error(2), [](int e){ printf("e=%d\n", e); }); (void)s; printf("ok\n"); }
