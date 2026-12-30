#include <algorithm>
#include <vector>
#include <string>
#include <list>
#include <iostream>

int main() {
    std::vector<int> v{1,2,3,2,4,2};
    auto rem = std::remove(v.begin(), v.end(), 2);       // returns past-the-end iterator
    auto it = v.erase(rem, v.end());                     // returns iterator after erased range
    std::cout << "vec=" << int(v.size()) << "," << int(it - v.begin()) << ",";
    for (int x : v) std::cout << x;

    std::string s = "aXbXc";
    auto it2 = s.erase(std::remove(s.begin(), s.end(), 'X'), s.end());
    std::cout << " str=" << s << "," << int(it2 - s.begin());

    std::list<int> l{1,5,1,9};
    auto li = l.erase(std::remove(l.begin(), l.end(), 1), l.end());  // list::erase returns iterator
    std::cout << " list=" << int(l.size()) << "," << (li == l.end());

    std::vector<int> u{1,1,2,2,3};
    auto last = std::unique(u.begin(), u.end());
    std::cout << " uniq_removed=" << int(u.end() - last) << " first3=" << u[0] << u[1] << u[2] << "\n";
    return 0;
}
