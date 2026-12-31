#include <unordered_set>
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_set<int> s; s.insert(1); s.insert(1);
    std::unordered_map<int,int> m; m[1] = 2;
    printf("%d %d\n", (int)s.size(), m[1]);
    return 0;
}
