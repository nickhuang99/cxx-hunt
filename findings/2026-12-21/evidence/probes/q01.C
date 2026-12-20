// init-capture from structured binding (C++20)
#include <tuple>
int main(){ auto [a,b] = std::tuple{1,2}; auto f = [a = a, b = b]{ return a+b; }; return f(); }
