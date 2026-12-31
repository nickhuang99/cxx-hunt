#include <algorithm>
#include <algorithm>
#include <algorithm>
#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "alpha beta gamma", pat = "beta";
    std::boyer_moore_horspool_searcher searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", it == hay.end() ? -1 : (int)(it - hay.begin()));
    return 0;
}
