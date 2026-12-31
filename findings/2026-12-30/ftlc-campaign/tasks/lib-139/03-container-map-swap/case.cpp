#include <map>
#include <cstdio>
int main() {
    std::map<int, int> a{{1, 1}}, b{{2, 2}, {3, 3}};
    a.swap(b);
    std::printf("a=%d b=%d a0=%d b0=%d\n", (int)a.size(), (int)b.size(), a.begin()->first, b.begin()->first);
    return 0;
}
