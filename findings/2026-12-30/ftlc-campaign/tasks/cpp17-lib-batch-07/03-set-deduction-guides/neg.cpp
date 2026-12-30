// negative probe: mixed types must NOT deduce (cppreference: std::array b{1,2u} / set{1,2u} ill-formed)
#include <set>
int main() { std::set s{1, 2u}; (void)s; return 0; }
