#include <execution>
int main(){ auto s = std::execution::upon_error(std::execution::just_error(1), [](int e){ return e+1; }); (void)s; }
