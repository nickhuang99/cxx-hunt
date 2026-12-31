#include <vector>
#include <cstdio>
int main() {
    std::vector<int> c; c.push_back(1); c.push_back(2); c.push_back(3);
    std::vector<int>::iterator it = c.begin();
    std::vector<int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(*c.begin()));
    return 0;
}
