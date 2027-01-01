#include <variant>
#include <type_traits>
struct C {};
void swap(C&, C&) = delete;
static_assert(!std::is_swappable_v<std::variant<C>>);
int main(){}
