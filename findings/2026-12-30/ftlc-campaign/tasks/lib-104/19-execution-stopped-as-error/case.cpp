#include <execution>
int main(){ auto s = std::execution::stopped_as_error(std::execution::just(1), 7); (void)s; }
