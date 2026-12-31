#include <set>
#include <cstdio>
int main() {
    std::multiset<int> a{1, 1, 2}, b{3};
    a.swap(b);
    std::printf("a=%d b=%d a0=%d\n", (int)a.size(), (int)b.size(), *a.begin());
    return 0;
}
