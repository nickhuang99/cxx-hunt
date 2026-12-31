#include <execution>
int main(){ auto s = std::execution::just_error(42); (void)s; }
