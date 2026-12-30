// neg1: variant_npos is const, not assignable
#include <variant>
int main(){ std::variant_npos = 0; return 0; }
