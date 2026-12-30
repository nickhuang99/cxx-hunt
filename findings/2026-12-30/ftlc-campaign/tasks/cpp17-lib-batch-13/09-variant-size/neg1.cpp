// neg1: variant_size on a non-variant type is incomplete
#include <variant>
int main(){ return (int)std::variant_size_v<int>; }
