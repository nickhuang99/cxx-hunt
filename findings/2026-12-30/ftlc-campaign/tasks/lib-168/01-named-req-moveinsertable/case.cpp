#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    std::string s(100, 'x');
    v.push_back(std::move(s));
    std::printf("n=%zu moved_from_size=%zu first=%c\n", v.size(), s.size(), v[0][0]);
    return 0;
}
