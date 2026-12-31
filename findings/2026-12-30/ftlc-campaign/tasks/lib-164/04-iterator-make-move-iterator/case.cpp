#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> src;
    src.push_back("alpha"); src.push_back("beta");
    std::vector<std::string> dst(std::make_move_iterator(src.begin()),
                                 std::make_move_iterator(src.end()));
    std::printf("n=%zu a=%s moved_from_empty=%d\n", dst.size(), dst[0].c_str(), (int)src[0].empty());
    return 0;
}
