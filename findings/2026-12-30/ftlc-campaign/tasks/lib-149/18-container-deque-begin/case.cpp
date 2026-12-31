#include <deque>
#include <cstdio>
int main() {
    std::deque<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::deque<int>::iterator it = c.begin();
    std::deque<int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(*c.begin()));
    return 0;
}
