// feature: std::queue::push_range (P1206R7, C++23)
// page: container/queue/push_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/push_range.html)
// why: 适配器 queue 没有迭代器/insert；C++23 给 push_range 让任意 range 一次性压入队尾
//      （等价于逐元素 push，FIFO 顺序由 range 顺序决定）。
// case: ① 典型（cppreference 例：push_range(initializer_list)）② 追加 std::list
//       ③ 空 range ④ 边界：用 std::deque 为底层容器；⑤ 顺序检查 front/back/size
#include <queue>
#include <list>
#include <vector>
#include <cstdio>
#include <initializer_list>

int main() {
    std::queue<int> q;
    q.push_range(std::initializer_list<int>{1, 3, 2, 4});
    std::list<int> more{5, 6};
    q.push_range(more);
    std::vector<int> empty;
    q.push_range(empty);

    int out[8], n = 0;
    while (!q.empty()) { out[n++] = q.front(); q.pop(); }
    std::printf("n=%d:", n);
    for (int i = 0; i < n; ++i) std::printf(" %d", out[i]);
    std::printf("\n");

    // priority_queue also has push_range (C++23)
    std::priority_queue<int> pq;
    pq.push_range(std::vector<int>{3, 1, 4, 1, 5});
    std::printf("pq size=%zu top=%d\n", pq.size(), pq.top());
    return 0;
}
