#include <execution>
int main(){ auto s = std::execution::read_env(std::execution::get_scheduler); (void)s; }
