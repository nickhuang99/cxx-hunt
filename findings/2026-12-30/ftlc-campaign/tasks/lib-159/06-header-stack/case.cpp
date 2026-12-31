#include <stack>
#include <cstdio>
int main(){ std::stack<int> s; s.push(1); s.push(2); s.pop(); std::printf("%d %d\n", s.top(), (int)s.size()); }
