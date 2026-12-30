// std::shift_left / std::shift_right (P0769R2) — -std=c++20
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
int main() {
  std::vector<int> a{1, 2, 3, 4, 5, 6, 7};
  auto e = std::shift_left(a.begin(), a.end(), 3);      // 4 5 6 7 ? ? ?
  std::cout << "left=" << (e - a.begin()) << " :";
  for (int x : a) std::cout << " " << x; std::cout << "\n";
  std::vector<int> b{1, 2, 3, 4, 5, 6, 7};
  auto f = std::shift_right(b.begin(), b.end(), 2);     // ? ? 1 2 3 4 5
  std::cout << "right=" << (f - b.begin()) << " :";
  for (int x : b) std::cout << " " << x; std::cout << "\n";
  // boundary: n == 0 -> unchanged, returns first (left) / first+0? right returns first + n = first
  std::vector<int> c{9, 8, 7};
  auto c0 = std::shift_left(c.begin(), c.end(), 0);
  auto c1 = std::shift_right(c.begin(), c.end(), 0);
  std::cout << "zero=" << (c0 - c.begin()) << " " << (c1 - c.begin()) << " :" << c[0] << c[1] << c[2] << "\n";
  // boundary: n >= distance -> returns first (left) / last (right)
  std::vector<int> d{1, 2, 3};
  auto d0 = std::shift_left(d.begin(), d.end(), 3);
  auto d1 = std::shift_left(d.begin(), d.end(), 10);
  std::vector<int> g{1, 2, 3};
  auto g0 = std::shift_right(g.begin(), g.end(), 3);
  auto g1 = std::shift_right(g.begin(), g.end(), 10);
  std::cout << "bigleft=" << (d0 == d.begin()) << (d1 == d.begin())
            << " bigright=" << (g0 == g.end()) << (g1 == g.end()) << "\n";
  // empty range
  std::vector<int> z;
  auto z0 = std::shift_left(z.begin(), z.end(), 1);
  auto z1 = std::shift_right(z.begin(), z.end(), 1);
  std::cout << "empty=" << (z0 == z.begin()) << (z1 == z.end()) << "\n";
  // shift works on arrays via pointers
  int arr[5]={1,2,3,4,5}; auto ap=std::shift_left(arr, arr+5, 2);
  std::cout << "arr=" << (ap - arr) << " :" << arr[0] << arr[1] << arr[2] << "\n";
}
