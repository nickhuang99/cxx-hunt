// C++23 guide (4): stack(InputIt, InputIt, Alloc) -- since C++23
#include <stack>
#include <vector>
#include <memory>
#include <cstdio>
int main(){ std::vector<int> v{1,5,3}; std::stack s(v.begin(), v.end(), std::allocator<int>()); printf("%d %zu\n", s.top(), s.size()); return 0; }
