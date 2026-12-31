#include <set>
#include <cstdio>
int main() {
    std::multiset<int> c; c.insert(3); c.insert(1); c.insert(1);
    int n = 0; for (std::multiset<int>::reverse_iterator i = c.rbegin(); i != c.rend(); ++i) ++n;
    std::multiset<int>::const_reverse_iterator cre = c.crend(); --cre;
    printf("rn=%d last=%d\n", n, (int)(*cre));
    return 0;
}
