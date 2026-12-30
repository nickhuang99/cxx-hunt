#include <queue>
#include <cstdio>
int main(){ printf("%d\n", (int)std::uses_allocator_v<std::priority_queue<int>, std::allocator<int>>); }
