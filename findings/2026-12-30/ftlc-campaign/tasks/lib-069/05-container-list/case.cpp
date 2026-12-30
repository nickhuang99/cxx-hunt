#include <list>
#include <cstdio>
int main() {
    std::list<int> a, b;
    a.push_back(3); a.push_back(1); a.push_back(2); a.push_back(2);
    b.push_back(0); b.push_back(5);
    a.sort();
    a.unique();
    b.sort();
    a.merge(b);
    a.reverse();
    std::printf("sz=%zu bs=%zu code=", a.size(), b.size());
    for (int x : a) std::printf("%d", x);
    std::printf("\n");
    return 0;
}
