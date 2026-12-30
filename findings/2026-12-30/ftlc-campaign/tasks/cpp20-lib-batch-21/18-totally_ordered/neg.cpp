// neg: OnlyLt provides == and < only -> not totally_ordered (needs >,<=,>=).
#include <concepts>
struct OnlyLt { int v; friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; } friend bool operator==(OnlyLt a, OnlyLt b) { return a.v == b.v; } };
template <std::totally_ordered T> bool lt(const T& a, const T& b) { return a < b; }
int main() { OnlyLt a{1}, b{2}; return lt(a, b); }
