#include <new>
constexpr bool f() { try { throw std::bad_alloc(); } catch (const std::exception&) { return true; } return false; }
static_assert(f());
int main() {}
