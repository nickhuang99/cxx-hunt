// deduction guides for std::queue — P0433R2 (C++17), cppreference container/queue/deduction_guides
#include <deque>
#include <iostream>
#include <list>
#include <queue>
#include <type_traits>
int main() {
    std::deque<int> d{1, 2, 3};
    std::queue q(d);                                          // (1) Container -> queue<value_type, Container>
    static_assert(std::is_same_v<decltype(q), std::queue<int, std::deque<int>>>);
    std::list<int> l{4, 5};
    std::queue q2(l);
    static_assert(std::is_same_v<decltype(q2), std::queue<int, std::list<int>>>);
    std::queue q3(std::deque<char>{'a', 'b'});                // rvalue container
    static_assert(std::is_same_v<decltype(q3), std::queue<char, std::deque<char>>>);
    std::cout << "q_front=" << q.front() << " q_size=" << q.size()
              << " q2_front=" << q2.front() << " q2_size=" << q2.size()
              << " q3_front=" << q3.front() << '\n';
    return 0;
}
