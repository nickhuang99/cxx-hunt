#include <iterator>
#include <vector>
#include <list>
#include <cstdio>
int main() {
    std::vector<int> v(5, 0);
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    std::vector<int>::difference_type a = std::distance(v.begin(), v.end());
    std::list<int>::difference_type b = std::distance(l.begin(), l.end());
    std::printf("a=%ld b=%ld\n", (long)a, (long)b);
    return 0;
}
