#include <string>
#include <iostream>
#include <algorithm>
int main() {
    std::string s = "hello";
    s += " world";
    s.push_back('!');
    s.insert(5, ",");
    s.erase(s.find("!"), 1);
    std::cout << "s=" << s << " len=" << s.size() << " e=" << s.empty() << "\n";
    std::cout << "f=" << s.find("world") << " n=" << (s.find("zz") == std::string::npos) << "\n";
    std::cout << "sub=" << s.substr(6, 5) << " cmp=" << s.compare(0, 5, "hello") << "\n";
    std::string rev(s);
    std::reverse(rev.begin(), rev.end());
    std::cout << "rev=" << rev << " front=" << s.front() << " back=" << s.back() << "\n";
    std::cout << "add=" << (s + "?") << " npos=" << (std::string::npos == std::size_t(-1)) << "\n";
    s.resize(5);
    s.append(3, 'x');
    std::cout << "r=" << s << " cap=" << (s.capacity() >= s.size()) << "\n";
    std::string e;
    e.clear();
    if (!e.empty()) e.pop_back();     // guarded: pop_back on empty is UB
    std::cout << "ce=" << e.size() << e.empty() << "\n";
    std::string pg = "ab";
    pg.pop_back();
    std::cout << "pg=" << pg << pg.size() << "\n";
    std::string take = s.substr(0, 3) + "!" ;
    std::cout << "take=" << take << " at=" << s.at(1) << "\n";
    return 0;
}
