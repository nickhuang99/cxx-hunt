// std::monostate::operator<=> is C++20 ([variant.relops]); under -std=c++17 it must be rejected
#include <variant>
int main(){ std::monostate a, b; return (a <=> b) == 0 ? 0 : 1; }
