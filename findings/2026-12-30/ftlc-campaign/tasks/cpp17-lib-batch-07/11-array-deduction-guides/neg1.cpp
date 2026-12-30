// negative: mixed argument types must be ill-formed (is_same_v<T,U> && ... must hold)
#include <array>
int main() { std::array b{1, 2u}; (void)b; return 0; }
