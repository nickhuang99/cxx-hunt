#include <list>
#include <cstdio>
int main() {
    std::list<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::list<int>::iterator it = c.begin();
    std::list<int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(*c.begin()));
    return 0;
}
