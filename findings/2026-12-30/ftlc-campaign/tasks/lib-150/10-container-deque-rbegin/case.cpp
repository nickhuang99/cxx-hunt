#include <deque>
#include <cstdio>
int main() {
    std::deque<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::deque<int>::reverse_iterator r = c.rbegin();
    std::deque<int>::const_reverse_iterator cr = c.crbegin();
    printf("r=%d same=%d nonend=%d\n", (int)(*r), (int)(cr == c.rbegin()), (int)(c.rend() != c.rbegin()));
    return 0;
}
