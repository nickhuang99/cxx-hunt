// holds_alternative<T> with duplicated alternative is ill-formed ([variant.get]/5); known #1003
#include <variant>
int main(){ std::variant<int,int> v; return std::holds_alternative<int>(v) ? 0 : 1; }
