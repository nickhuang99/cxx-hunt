#include <map>
#include <cstdio>
int main() {
    std::multimap<int,int> c; c.insert(std::make_pair(1,10)); c.insert(std::make_pair(1,11)); c.insert(std::make_pair(2,20));
    std::multimap<int,int>::iterator e = c.end();
    std::multimap<int,int>::const_iterator ce = c.cend();
    int n = 0; for (std::multimap<int,int>::iterator i = c.begin(); i != e; ++i) ++n;
    --e;
    printf("n=%d last=%d ceq=%d\n", n, (int)(e->first), (int)(ce == c.cend()));
    return 0;
}
