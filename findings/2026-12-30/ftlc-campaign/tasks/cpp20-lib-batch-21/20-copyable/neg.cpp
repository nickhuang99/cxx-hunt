// neg: MoveOnly (deleted copy ctor) is not std::copyable.
#include <concepts>
struct MoveOnly { MoveOnly() = default; MoveOnly(MoveOnly&&) = default; MoveOnly(const MoveOnly&) = delete; };
template <std::copyable T> T cp(T x) { return x; }
int main() { return (int)sizeof(cp(MoveOnly{})); }
