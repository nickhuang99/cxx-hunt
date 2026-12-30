// neg: private inheritance C : private A must NOT satisfy std::derived_from<C, A>.
#include <concepts>
class A {};
class C : private A {};
template <std::derived_from<A> T> int f(T) { return 1; }
int main() { return f(C{}); }
