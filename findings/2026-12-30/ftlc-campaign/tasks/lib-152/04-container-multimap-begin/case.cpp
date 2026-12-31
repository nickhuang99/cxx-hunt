#include <map>
#include <cstdio>
int main() {
    std::multimap<int,int> c; c.insert(std::make_pair(1,10)); c.insert(std::make_pair(1,11)); c.insert(std::make_pair(2,20));
    std::multimap<int,int>::iterator it = c.begin();
    std::multimap<int,int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(it->first));
    return 0;
}
