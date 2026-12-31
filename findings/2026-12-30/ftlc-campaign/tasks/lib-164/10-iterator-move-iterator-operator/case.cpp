#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.push_back("hello");
    std::move_iterator<std::vector<std::string>::iterator> it(v.begin());
    std::string s = *it;
    std::move_iterator<std::vector<std::string>::iterator> git = it;
    std::printf("s=%s moved=%zu\n", s.c_str(), v[0].size());
    return 0;
}
