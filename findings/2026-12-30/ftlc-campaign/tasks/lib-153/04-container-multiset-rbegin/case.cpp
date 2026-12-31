#include <set>
#include <cstdio>
int main() {
    std::multiset<int> c; c.insert(3); c.insert(1); c.insert(1);
    std::multiset<int>::reverse_iterator r = c.rbegin();
    std::multiset<int>::const_reverse_iterator cr = c.crbegin();
    printf("r=%d same=%d nonend=%d\n", (int)(*r), (int)(cr == c.rbegin()), (int)(c.rend() != c.rbegin()));
    return 0;
}
