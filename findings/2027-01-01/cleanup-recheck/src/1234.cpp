#include <type_traits>
struct D { int x; D() = default; };
static_assert(std::is_aggregate<D>::value, "defaulted-on-first-declaration ctor is not user-provided -> aggregate in C++17");
int main(){ return std::is_aggregate<D>::value ? 0 : 1; }
