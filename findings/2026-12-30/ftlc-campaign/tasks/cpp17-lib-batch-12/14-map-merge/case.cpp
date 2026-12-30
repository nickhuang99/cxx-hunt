// std::map::merge (C++17, P0083R3): unique destination keeps duplicates in source,
// lvalue / rvalue source, multimap source, self-merge no-op, references stay valid.
#include <cstdio>
#include <map>
#include <string>
int main() {
    std::map<int, std::string> a{{1, "one"}, {2, "two"}};
    std::map<int, std::string> b{{2, "DUP"}, {3, "three"}};
    const std::string* p3 = &b.find(3)->second;
    a.merge(b);
    printf("a=%zu b=%zu a2=%s b2=%s refok=%d\n", a.size(), b.size(), a[2].c_str(), b.begin()->second.c_str(), (int)(p3 == &a.find(3)->second));
    std::map<int, std::string> c{{9, "nine"}};
    a.merge(std::move(c));
    printf("rv a=%zu c=%zu a9=%s\n", a.size(), c.size(), a[9].c_str());
    // merge from a multimap source (only the first key goes where the destination has none)
    std::multimap<int, std::string> mm{{2, "mm2"}, {4, "mm4"}, {4, "mm4b"}};
    a.merge(mm);
    printf("mm a=%zu mm=%zu a4=%s\n", a.size(), mm.size(), a[4].c_str());
    a.merge(a);
    printf("self a=%zu\n", a.size());
    return 0;
}
