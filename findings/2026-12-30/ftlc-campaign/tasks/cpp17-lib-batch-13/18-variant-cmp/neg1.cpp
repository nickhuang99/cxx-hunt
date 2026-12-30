// neg1: variant operator== requires the alternative to be equality-comparable
#include <variant>
struct NoCmp { int x; };
int main(){ std::variant<int, NoCmp> a = 1, b = 1; return a == b; }
