#include <execution>
int main(){ auto s = std::execution::stopped_as_optional(std::execution::just(1)); (void)s; }
