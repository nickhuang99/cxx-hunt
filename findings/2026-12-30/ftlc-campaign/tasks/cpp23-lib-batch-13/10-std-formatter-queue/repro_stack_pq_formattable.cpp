// std::formattable<stack<int>, char>, <priority_queue<int>, char>, <queue<int>, char> must all be true (C++23 P2286R8).
#include <format>
#include <stack>
#include <queue>
#include <cstdio>
int main(){
    std::printf("stack=%d pq=%d queue=%d\n",
        (int)std::formattable<std::stack<int>, char>,
        (int)std::formattable<std::priority_queue<int>, char>,
        (int)std::formattable<std::queue<int>, char>);
    return 0;
}
