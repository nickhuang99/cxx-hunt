#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <iostream>

int main() {
    std::map<std::string,int> m{{"a",1},{"b",2}};
    std::set<int> s{1,2,3};
    std::unordered_map<int,int> um{{1,10},{2,20}};
    std::unordered_set<std::string> us{"x","y"};
    std::multimap<int,int> mm{{1,1},{1,2}};
    std::cout << m.contains("a") << m.contains("z")
              << s.contains(2) << s.contains(9)
              << um.contains(2) << um.contains(3)
              << us.contains("x") << us.contains("q")
              << mm.contains(1) << mm.contains(5) << "\n";
    // mixed lookup with a transparent comparator
    std::map<std::string,int,std::less<>> tm{{"key",1}};
    std::cout << tm.contains("key") << tm.contains("nokey") << "\n";
    return 0;
}
