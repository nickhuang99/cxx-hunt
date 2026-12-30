// C++23 P2077R3 heterogeneous extract(K&&) (since C++23)
#include <unordered_map>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_map<std::string, int, H, E> m{{"a", 1}}; auto nh = m.extract(std::string_view("a")); return (int)nh.empty(); }
