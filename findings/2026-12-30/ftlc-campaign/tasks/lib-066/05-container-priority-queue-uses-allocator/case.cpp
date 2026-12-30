#include <queue>
#include <vector>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::priority_queue<int, std::vector<int>, std::less<int> >,
                                std::allocator<int> >::value;
    bool f = std::uses_allocator<std::priority_queue<int>, int>::value;
    std::printf("t=%d f=%d\n", (int)t, (int)f);
    return 0;
}
