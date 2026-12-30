// std::unordered_set (C++11, container/unordered set)
#include <unordered_set>
#include <cstdio>
#include <string>
int main() {
    std::unordered_set<int> s = {1, 2, 3, 2};
    s.insert(4);
    s.emplace(5);
    printf("size=%zu has3=%zu has9=%zu\n", s.size(), s.count(3), s.count(9));
    auto it = s.find(4);
    printf("found=%d\n", it != s.end() ? *it : -1);
    s.erase(3);
    printf("after_erase size=%zu\n", s.size());
    s.rehash(64);
    s.reserve(128);
    printf("buckets_ge64=%d load_ok=%d\n", (int)(s.bucket_count() >= 64), (int)(s.load_factor() <= s.max_load_factor()));
    std::unordered_set<std::string> ss;
    ss.insert(std::string("hello"));
    std::unordered_set<std::string>::iterator sit = ss.begin();
    printf("str=%s\n", sit->c_str());
    s.clear();
    printf("empty=%d\n", (int)s.empty());
    return 0;
}
