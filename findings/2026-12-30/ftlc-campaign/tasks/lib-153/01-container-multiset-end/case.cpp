#include <set>
#include <cstdio>
int main() {
    std::multiset<int> c; c.insert(3); c.insert(1); c.insert(1);
    std::multiset<int>::iterator e = c.end();
    std::multiset<int>::const_iterator ce = c.cend();
    int n = 0; for (std::multiset<int>::iterator i = c.begin(); i != e; ++i) ++n;
    --e;
    printf("n=%d last=%d ceq=%d\n", n, (int)(*e), (int)(ce == c.cend()));
    return 0;
}
