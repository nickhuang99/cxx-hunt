// variant::visit member (C++26, P2637R3) is accepted under -std=c++17
#include <variant>
int main(){ std::variant<int,double> v = 1; return v.visit([](auto x){ return (int)x; }); }
