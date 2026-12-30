#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.push_back("a"); v.push_back("bb");
    std::move_iterator<std::vector<std::string>::iterator> it(v.begin());
    std::string s = it[1];
    std::printf("s=%s\n", s.c_str());
    return 0;
}
