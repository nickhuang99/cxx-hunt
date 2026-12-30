#include <cstdio>
#include <functional>
#include <vector>

struct Source {
    int n;
    operator std::function<int()>() const {
        return [n = n] { return n; };
    }
};

int main() {
    std::vector<std::function<int()>> v;
    v.emplace_back(Source{4});
    std::printf("%d\n", v[0]());
}
