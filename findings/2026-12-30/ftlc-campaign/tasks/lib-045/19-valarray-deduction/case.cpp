// deduction guides for std::valarray (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/valarray/deduction_guides.html
#include <valarray>
#include <cstdio>
int main(){ std::valarray<int> v{1,2,3}; printf("%zu %d\n", v.size(), (int)v.sum()); return 0; }
