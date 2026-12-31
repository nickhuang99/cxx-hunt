#include <list>
#include <cstdio>
int main() {
    std::list<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    int n = 0; for (std::list<int>::reverse_iterator i = c.rbegin(); i != c.rend(); ++i) ++n;
    std::list<int>::const_reverse_iterator cre = c.crend(); --cre;
    printf("rn=%d last=%d\n", n, (int)(*cre));
    return 0;
}
