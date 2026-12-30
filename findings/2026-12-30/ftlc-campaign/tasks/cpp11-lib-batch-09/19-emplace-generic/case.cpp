// emplace on std::unordered_map / std::unordered_set (container/set/emplace family)
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <cstdio>
int main() {
    std::unordered_map<std::string,int> m;
    auto p = m.emplace("key", 7);
    printf("ok=%d k=%s v=%d size=%zu\n", (int)p.second, p.first->first.c_str(), p.first->second, m.size());
    auto p2 = m.emplace("key", 8);           // duplicate: not inserted, existing kept
    printf("dup=%d v=%d size=%zu\n", (int)p2.second, p2.first->second, m.size());
    std::unordered_set<std::string> s;
    s.emplace(3, 'z');                        // std::string(3,'z')
    auto q = s.emplace("zzz");                // duplicate of the in-place built string
    printf("s_size=%zu dup=%d\n", s.size(), (int)q.second);
    std::unordered_map<int,int> im;
    im.emplace(1, 10); im.emplace(2, 20);
    printf("sum=%d\n", im[1] + im[2]);
    return 0;
}
