#include <type_traits>
int main(){ return std::is_implicit_lifetime<int>::value ? 0 : 1; }
