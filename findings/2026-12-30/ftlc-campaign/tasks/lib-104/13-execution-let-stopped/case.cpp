#include <execution>
int main(){ auto s = std::execution::let_stopped(std::execution::just(1), []{ return std::execution::just(2); }); (void)s; }
