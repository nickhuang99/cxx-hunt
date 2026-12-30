#include <spanstream>
#include <type_traits>
// cppreference: basic_spanbuf& operator=( const basic_spanbuf& ) = delete;  (since C++23)
static_assert(!std::is_copy_assignable_v<std::spanbuf>, "basic_spanbuf copy assignment must be deleted");
int main(){}
