#include <vector>
#include <cstdio>
struct E {
    static int alive;
    int v;
    E(int x) : v(x) { ++alive; }
    E(const E& o) : v(o.v) { ++alive; }
    ~E() { --alive; }
};
int E::alive = 0;
int main() {
    {
        std::vector<E> v;
        v.push_back(E(1)); v.push_back(E(2));
        v.erase(v.begin());
        std::printf("n=%zu alive=%d\n", v.size(), E::alive);
    }
    std::printf("final_alive=%d\n", E::alive);
    return 0;
}
