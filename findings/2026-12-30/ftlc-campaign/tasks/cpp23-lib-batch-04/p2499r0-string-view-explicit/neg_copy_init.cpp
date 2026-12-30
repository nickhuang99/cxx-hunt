#include <string_view>
#include <vector>
int main(){ std::vector<char> v{'a','b'}; std::string_view sv = v; (void)sv; } // explicit ctor -> copy-init must fail
