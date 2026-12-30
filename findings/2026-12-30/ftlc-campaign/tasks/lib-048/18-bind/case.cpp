// std::bind (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/bind.html
#include <functional>
#include <cstdio>
int add(int a, int b, int c){ return a+b+c; }
int main(){ auto f = std::bind(add, 1, std::placeholders::_1, 3); printf("%d\n", f(2)); return 0; }
