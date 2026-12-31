#include <execution>
int main(){ auto s = std::execution::when_all(std::execution::just(1), std::execution::just(2)); (void)s; }
