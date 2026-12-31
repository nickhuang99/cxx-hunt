#include <execution>
int main(){ auto s = std::execution::let_value(std::execution::just(1), [](int x){ return std::execution::just(x+1); }); (void)s; }
