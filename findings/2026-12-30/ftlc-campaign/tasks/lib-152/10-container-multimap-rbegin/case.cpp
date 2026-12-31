#include <map>
#include <cstdio>
int main() {
    std::multimap<int,int> c; c.insert(std::make_pair(1,10)); c.insert(std::make_pair(1,11)); c.insert(std::make_pair(2,20));
    std::multimap<int,int>::reverse_iterator r = c.rbegin();
    std::multimap<int,int>::const_reverse_iterator cr = c.crbegin();
    printf("r=%d same=%d nonend=%d\n", (int)(r->first), (int)(cr == c.rbegin()), (int)(c.rend() != c.rbegin()));
    return 0;
}
