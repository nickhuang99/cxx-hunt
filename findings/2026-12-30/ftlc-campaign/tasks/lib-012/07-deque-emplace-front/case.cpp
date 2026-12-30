#include <deque>
#include <cstdio>
int main(){ std::deque<int> d; d.emplace_front(3); printf("%d\n", d.front()); }
