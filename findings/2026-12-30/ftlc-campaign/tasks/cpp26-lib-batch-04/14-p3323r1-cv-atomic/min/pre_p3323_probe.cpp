#include <atomic>
#include <type_traits>
static_assert(std::is_same_v<std::atomic_ref<const int>::value_type, int>); // P3323R1: value_type is remove_cv_t<T>
int main() {}
