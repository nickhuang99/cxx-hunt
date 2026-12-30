// neg: a type with a deleted destructor is not std::destructible.
#include <concepts>
struct NoDtor { ~NoDtor() = delete; };
template <std::destructible T> int kill(T) { return 1; }
int main() { return kill(NoDtor{}); }
