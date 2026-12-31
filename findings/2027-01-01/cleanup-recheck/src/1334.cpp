#include <functional>
#include <type_traits>
static_assert(!std::is_same_v<std::copyable_function<void()>, std::function<void()>>);
int main(){}
