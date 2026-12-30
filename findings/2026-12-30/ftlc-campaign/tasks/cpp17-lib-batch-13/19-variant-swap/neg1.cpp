// neg1: swap<variant> requires alternatives to be swappable -> variant with const int alternative
#include <variant>
#include <utility>
int main(){ std::variant<const int, double> a, b; std::swap(a,b); return 0; }
