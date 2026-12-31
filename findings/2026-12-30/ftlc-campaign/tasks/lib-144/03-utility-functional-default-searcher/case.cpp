#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "abcabx", pat = "ab";
    auto searcher = std::default_searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", (int)(it - hay.begin()));
    return 0;
}
