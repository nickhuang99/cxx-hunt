// cppreference guide (5): priority_queue(InputIt, InputIt, Comp, Alloc) since C++17 (LWG 3506)
#include <cstdio>
#include <queue>
#include <vector>
#include <functional>
#include <memory>
int main(){ std::vector<int> v{1,2,3}; std::priority_queue a(v.begin(), v.end(), std::greater<int>(), std::allocator<int>()); (void)a; std::puts("ok"); return 0; }
