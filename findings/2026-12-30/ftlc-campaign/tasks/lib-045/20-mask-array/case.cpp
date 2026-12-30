// std::mask_array (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/valarray/mask_array.html
#include <valarray>
#include <cstdio>
int main(){ std::valarray<int> v{1,2,3,4}; std::valarray<bool> m{false,true,false,true};
  v[m] = 9; printf("%d %d %d\n", v[0], v[1], v[3]); return 0; }
