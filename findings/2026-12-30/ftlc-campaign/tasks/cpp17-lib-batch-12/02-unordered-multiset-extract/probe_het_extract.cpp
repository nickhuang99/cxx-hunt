// C++23 P2077R3 heterogeneous extract(K&&): since C++23 (cppreference extract (3))
#include <unordered_set>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main(){ std::unordered_multiset<std::string,H,E> s{"a"}; auto nh = s.extract(std::string_view("a")); return (int)nh.empty(); }
