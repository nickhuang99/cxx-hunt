// guide (3) stack(InputIt, InputIt) is since C++23 (cppreference) -> rejected under -std=c++17
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,5,3}; std::stack s(v.begin(), v.end()); printf("%d %zu\n", s.top(), s.size()); return 0; }
