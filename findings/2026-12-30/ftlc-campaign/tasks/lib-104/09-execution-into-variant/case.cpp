#include <execution>
int main(){ auto s = std::execution::into_variant(std::execution::just(1)); (void)s; }
