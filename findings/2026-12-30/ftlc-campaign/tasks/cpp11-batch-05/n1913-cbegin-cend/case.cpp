// N1913/LWG1192 cbegin/cend/crbegin/crend member functions of containers (C++11):
// const_iterator accessors that always return const_iterator even on a non-const container.
#include <cstdio>
#include <vector>
#include <map>
#include <string>
#include <type_traits>
int main() {
    std::vector<int> v; v.push_back(10); v.push_back(20); v.push_back(30);
    static_assert(std::is_same<decltype(v.begin()), std::vector<int>::iterator>::value, "begin");
    static_assert(std::is_same<decltype(v.cbegin()), std::vector<int>::const_iterator>::value, "cbegin");
    static_assert(std::is_same<decltype(v.rbegin()), std::vector<int>::reverse_iterator>::value, "rbegin");
    static_assert(std::is_same<decltype(v.crbegin()), std::vector<int>::const_reverse_iterator>::value, "crbegin");
    int fwd = 0; for (std::vector<int>::const_iterator it = v.cbegin(); it != v.cend(); ++it) fwd += *it;
    int rev = 0; for (std::vector<int>::const_reverse_iterator it = v.crbegin(); it != v.crend(); ++it) rev = rev * 10 + *it;
    std::map<std::string, int> mp; mp["a"] = 1; mp["b"] = 2;
    int msum = 0; for (std::map<std::string, int>::const_iterator it = mp.cbegin(); it != mp.cend(); ++it) msum += it->second;
    std::string str("abc");
    char buf[4] = {0,0,0,0}; int n = 0;
    for (std::string::const_iterator it = str.cbegin(); it != str.cend(); ++it) buf[n++] = *it;
    std::printf("fwd=%d rev=%d msum=%d str=%s\n", fwd, rev, msum, buf);
    return 0;
}
