// neg: NoDef has no default constructor.
#include <concepts>
struct NoDef { NoDef(int) {} };
template <std::default_initializable T> T make() { return T(); }
int main() { make<NoDef>(); return 0; }
