// std::visit<R> (C++20, P0655R1) accepted under -std=c++17
#include <variant>
int main(){ std::variant<int,double> v = 1; return std::visit<int>([](auto x){ return (int)x; }, v); }
