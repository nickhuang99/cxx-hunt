// neg1: bad_variant_access has no constructor from int
#include <variant>
int main(){ std::bad_variant_access e(1); return 0; }
