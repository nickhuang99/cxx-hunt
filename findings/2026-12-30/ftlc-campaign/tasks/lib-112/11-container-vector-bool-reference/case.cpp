#include <vector>
#include <cstdio>
int main(){ std::vector<bool> v{true, false}; std::vector<bool>::reference r = v[0];
  r = false; std::printf("%d %d\n", (int)v[0], (int)v[1]); }
