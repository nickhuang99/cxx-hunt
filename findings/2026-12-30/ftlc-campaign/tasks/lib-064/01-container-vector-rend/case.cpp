#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v;
    v.push_back(1); v.push_back(2); v.push_back(3);
    int sum = 0;
    for (std::vector<int>::reverse_iterator it = v.rbegin(); it != v.rend(); ++it) sum = sum * 10 + *it;
    const std::vector<int>& cv = v;
    std::vector<int>::const_reverse_iterator cit = cv.crend();
    --cit;
    std::vector<int>::difference_type d = cv.rend() - cv.rbegin();
    std::printf("sum=%d first=%d d=%ld back=%d\n", sum, *cit, (long)d, *v.rbegin());
    return 0;
}
