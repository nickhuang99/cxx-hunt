#include <execution>
#include <cstdio>
int main(){ auto s = std::execution::let_error(std::execution::just_error(3), [](int e){ return std::execution::just(e); }); (void)s; printf("ok\n"); }
