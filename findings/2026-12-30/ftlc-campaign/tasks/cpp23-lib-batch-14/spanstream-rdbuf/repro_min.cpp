#include <spanstream>
#include <type_traits>
#include <utility>
// cppreference: std::basic_spanbuf<CharT,Traits>* rdbuf() const noexcept;  (since C++23)
static_assert(noexcept(std::declval<std::spanstream&>().rdbuf()), "rdbuf() must be noexcept");
int main(){}
