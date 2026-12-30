#include <queue>
#include <vector>
#include <string>
#include <cstdio>
struct Item { int pri; std::string name; Item(int p, const char* n) : pri(p), name(n) {} };
struct Cmp { bool operator()(const Item& a, const Item& b) const { return a.pri < b.pri; } };
int main() {
    std::priority_queue<Item, std::vector<Item>, Cmp> q;
    q.emplace(1, "low");
    q.emplace(3, "high");
    q.emplace(2, "mid");
    std::printf("sz=%zu top=%d:%s\n", q.size(), q.top().pri, q.top().name.c_str());
    return 0;
}
