#include <type_traits>
int main(){ return std::negation<std::true_type>::value == false ? 0 : 1; }
