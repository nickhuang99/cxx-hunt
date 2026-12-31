#include <queue>
#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2}; std::queue<int> q(d); std::printf("%zu %d\n", q.size(), q.front()); }
