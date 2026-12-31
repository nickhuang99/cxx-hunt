#include <execution>
int main(){ auto s = std::execution::let_error(std::execution::just_error(1), [](int e){ return std::execution::just(e); }); (void)s; }
