// neg1: get<T> on duplicate alternative type is ill-formed
#include <variant>
int main(){ std::variant<int,int> v=1; return std::get<int>(v); }
