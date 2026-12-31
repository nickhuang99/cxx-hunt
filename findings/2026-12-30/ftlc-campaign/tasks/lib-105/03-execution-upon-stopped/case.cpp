#include <execution>
int main(){ auto s = std::execution::upon_stopped(std::execution::just(1), []{ return 2; }); (void)s; }
