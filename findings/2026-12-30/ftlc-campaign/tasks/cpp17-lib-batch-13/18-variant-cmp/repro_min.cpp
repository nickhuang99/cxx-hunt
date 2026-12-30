// operator<=> for std::variant is C++20 ([variant.relops]); accepted under -std=c++17
#include <variant>
int main(){ std::variant<int,double> a = 1, b = 2; return (a <=> b) > 0; }
