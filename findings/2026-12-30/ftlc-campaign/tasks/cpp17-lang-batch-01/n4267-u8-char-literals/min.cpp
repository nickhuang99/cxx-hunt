#include <type_traits>
static_assert(std::is_same<decltype(u8'a'), char>::value, "u8'a' must be char in C++17");
int main(){ return 0; }
