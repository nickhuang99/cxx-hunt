#include <type_traits>
int main(){ return std::is_swappable<int>::value && std::is_nothrow_swappable<int>::value ? 0 : 1; }
