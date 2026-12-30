#include <queue>
#include <deque>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::queue<int, std::deque<int, std::allocator<int> > >,
                                std::allocator<int> >::value;
    bool f = std::uses_allocator<std::queue<int>, int>::value;
    std::queue<int> q((std::allocator<int>()));
    q.push(1);
    std::printf("t=%d f=%d sz=%zu\n", (int)t, (int)f, q.size());
    return 0;
}
