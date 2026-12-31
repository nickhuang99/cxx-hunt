#include <set>
#include <cstdio>
int main() {
    std::set<int> a{1, 2}, b{9};
    swap(a, b);
    std::printf("a=%d b=%d a0=%d b0=%d\n", (int)a.size(), (int)b.size(), *a.begin(), *b.begin());
    return 0;
}
