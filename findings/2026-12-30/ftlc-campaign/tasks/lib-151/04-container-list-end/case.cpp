#include <list>
#include <cstdio>
int main() {
    std::list<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::list<int>::iterator e = c.end();
    std::list<int>::const_iterator ce = c.cend();
    int n = 0; for (std::list<int>::iterator i = c.begin(); i != e; ++i) ++n;
    --e;
    printf("n=%d last=%d ceq=%d\n", n, (int)(*e), (int)(ce == c.cend()));
    return 0;
}
