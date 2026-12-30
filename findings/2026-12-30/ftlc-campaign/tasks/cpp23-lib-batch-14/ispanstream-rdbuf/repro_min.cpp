#include <spanstream>
#include <span>
#include <utility>
#include <type_traits>
// cppreference: std::basic_spanbuf<CharT,Traits>* rdbuf() const noexcept;  (since C++23)
static_assert(noexcept(std::declval<std::ispanstream&>().rdbuf()), "rdbuf() must be noexcept");
int main(){}
