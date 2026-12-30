// neg: MoveOnly has a deleted copy constructor -> not copy_constructible.
#include <concepts>
struct MoveOnly { MoveOnly() = default; MoveOnly(MoveOnly&&) = default; MoveOnly(const MoveOnly&) = delete; };
template <std::copy_constructible T> T dup(const T& x) { return T(x); }
int main() { MoveOnly m; dup(m); return 0; }
