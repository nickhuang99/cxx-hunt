#include <execution>
#include <type_traits>
static_assert(std::is_execution_policy<int>::value, "int is not an execution policy");
int main(){}
