#include <vector>
#include <cstdio>
int main() {
    std::vector<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::vector<int>::reverse_iterator r = c.rbegin();
    std::vector<int>::const_reverse_iterator cr = c.crbegin();
    printf("r=%d same=%d nonend=%d\n", (int)(*r), (int)(cr == c.rbegin()), (int)(c.rend() != c.rbegin()));
    return 0;
}
