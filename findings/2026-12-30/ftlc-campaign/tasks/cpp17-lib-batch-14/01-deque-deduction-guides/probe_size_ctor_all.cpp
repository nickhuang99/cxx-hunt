// guide-less CTAD for sequence containers: no C++17 guide takes a single size argument
// ([container.adaptors]/(1)-(6) guides are (It,It[,Alloc]) / initializer_list; a bare d(3) must not deduce).
// ftlc accepts vector/deque/list/forward_list (cc=0), gcc 16.2.0 and clang 23.1.7 reject (cc=1).
#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector v(3);
    std::deque d(3);
    std::list l(3);
    std::forward_list f(3);
    printf("v=%d d=%d l=%d f=%d\n",
           (int)std::is_same_v<decltype(v), std::vector<int>>,
           (int)std::is_same_v<decltype(d), std::deque<int>>,
           (int)std::is_same_v<decltype(l), std::list<int>>,
           (int)std::is_same_v<decltype(f), std::forward_list<int>>);
    return 0;
}
