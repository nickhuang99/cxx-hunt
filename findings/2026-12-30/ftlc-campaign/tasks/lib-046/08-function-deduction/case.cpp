// deduction guides for std::function (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function/deduction_guides.html
#include <functional>
#include <cstdio>
int add(int a, int b){ return a + b; }
int main(){ std::function f = add; printf("%d\n", f(2, 3)); return 0; }
