#include <algorithm>
#include <type_traits>
static_assert(std::is_class_v<std::remove_cvref_t<decltype(std::find)>>); // P3136R1: std::find is a function object
int main() {}
