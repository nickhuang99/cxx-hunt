// neg1: get_if requires a pointer to variant, not a reference
#include <variant>
int main(){ std::variant<int,double> v=1; return std::get_if<int>(v) != nullptr; }
