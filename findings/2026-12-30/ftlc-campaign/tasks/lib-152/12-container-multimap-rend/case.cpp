#include <map>
#include <cstdio>
int main() {
    std::multimap<int,int> c; c.insert(std::make_pair(1,10)); c.insert(std::make_pair(1,11)); c.insert(std::make_pair(2,20));
    int n = 0; for (std::multimap<int,int>::reverse_iterator i = c.rbegin(); i != c.rend(); ++i) ++n;
    std::multimap<int,int>::const_reverse_iterator cre = c.crend(); --cre;
    printf("rn=%d last=%d\n", n, (int)(cre->first));
    return 0;
}
