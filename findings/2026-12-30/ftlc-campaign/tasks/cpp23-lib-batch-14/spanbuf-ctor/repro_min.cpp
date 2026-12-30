#include <spanstream>
#include <type_traits>
// cppreference: basic_spanbuf( const basic_spanbuf& ) = delete;  (4) (since C++23)
static_assert(!std::is_copy_constructible_v<std::spanbuf>, "basic_spanbuf copy ctor must be deleted");
int main(){}
