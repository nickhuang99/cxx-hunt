#include <stack>
#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2}; std::stack<int> s(d); std::printf("%zu %d\n", s.size(), s.top()); }
