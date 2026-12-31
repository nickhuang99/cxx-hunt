#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "hello world", pat = "world";
    std::boyer_moore_searcher searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", it == hay.end() ? -1 : (int)(it - hay.begin()));
    return 0;
}
