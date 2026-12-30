// neg: CopyOnly has a deleted move constructor -> not move_constructible.
#include <concepts>
struct CopyOnly { CopyOnly() = default; CopyOnly(const CopyOnly&) = default; CopyOnly(CopyOnly&&) = delete; };
template <std::move_constructible T> T pass(T&& x) { return T(static_cast<T&&>(x)); }
int main() { CopyOnly c; pass(static_cast<CopyOnly&&>(c)); return 0; }
