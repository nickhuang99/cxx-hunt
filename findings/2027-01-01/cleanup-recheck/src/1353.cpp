#include <type_traits>
struct V {}; struct D : virtual V {};
static_assert(std::is_virtual_base_of_v<V, D>);
int main() { return 0; }
