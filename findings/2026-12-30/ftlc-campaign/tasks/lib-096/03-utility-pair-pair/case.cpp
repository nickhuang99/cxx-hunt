#include <utility>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> p(1, "a");
    std::pair<int, std::string> q = p;
    std::printf("first=%d second=%s eq=%d\n", q.first, q.second.c_str(), (int)(p == q));
    return 0;
}
