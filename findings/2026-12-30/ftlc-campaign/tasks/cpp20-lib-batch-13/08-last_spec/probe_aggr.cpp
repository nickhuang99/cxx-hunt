// companion probe: is_aggregate must be false for a class with an explicit user-declared default ctor
#include <chrono>
#include <type_traits>
static_assert(!std::is_aggregate_v<std::chrono::last_spec>, "last_spec must not be an aggregate ([time.cal.last])");
int main(){}
