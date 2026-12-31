#include <set>
#include <cstdio>
int main() {
    std::multiset<int> c; c.insert(3); c.insert(1); c.insert(1);
    std::multiset<int>::iterator it = c.begin();
    std::multiset<int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(*c.begin()));
    return 0;
}
