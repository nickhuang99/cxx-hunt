#include <type_traits>
struct NoType {};
static_assert(std::is_same<NoType::type, int>::value, "should fail");
int main() { return 0; }
