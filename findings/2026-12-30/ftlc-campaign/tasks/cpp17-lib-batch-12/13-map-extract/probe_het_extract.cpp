// C++23 P2077R3 heterogeneous extract(K&&) on map with a transparent comparator
#include <map>
#include <string>
#include <string_view>
struct C { using is_transparent = void; bool operator()(std::string_view a, std::string_view b) const { return a < b; } };
int main(){ std::map<std::string,int,C> m{{"a",1}}; auto nh = m.extract(std::string_view("a")); return (int)nh.empty(); }
