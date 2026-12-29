#include <type_traits>
auto (*p)() -> int = nullptr;
static_assert(std::is_same_v<decltype(p), int(*)()>);
int main(){}
