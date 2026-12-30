// cppreference guide (4): priority_queue(InputIt, InputIt, Alloc) since C++17 (LWG 3506)
#include <cstdio>
#include <queue>
#include <vector>
#include <memory>
int main(){ std::vector<int> v{1,2,3}; std::priority_queue a(v.begin(), v.end(), std::allocator<int>()); (void)a; std::puts("ok"); return 0; }
