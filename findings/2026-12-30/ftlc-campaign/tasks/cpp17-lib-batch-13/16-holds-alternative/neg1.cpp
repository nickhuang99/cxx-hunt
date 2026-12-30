// neg1: holds_alternative<T> where T is not an alternative is ill-formed ([variant.get]/5)
#include <variant>
int main(){ std::variant<int, double> v = 1; return std::holds_alternative<float>(v); }
