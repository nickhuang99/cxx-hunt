#include <vector>
#include <cstdio>
int main() {
    std::vector<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::vector<int>::iterator e = c.end();
    std::vector<int>::const_iterator ce = c.cend();
    int n = 0; for (std::vector<int>::iterator i = c.begin(); i != e; ++i) ++n;
    --e;
    printf("n=%d last=%d ceq=%d\n", n, (int)(*e), (int)(ce == c.cend()));
    return 0;
}
