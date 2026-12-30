// rbegin / crbegin on std::map (container/set/rbegin family)
#include <map>
#include <string>
#include <type_traits>
#include <cstdio>
int main() {
    std::map<int,std::string> m = {{1,"a"},{2,"b"},{3,"c"}};
    auto r = m.rbegin();
    auto cr = m.crbegin();
    printf("last=%d:%s cr=%d same=%d\n", r->first, r->second.c_str(), cr->first, (int)(r->first == cr->first));
    static_assert(std::is_same<decltype(m.crbegin()), std::map<int,std::string>::const_reverse_iterator>::value, "type");
    std::string order;
    for (auto i = m.rbegin(); i != m.rend(); ++i) order += i->second;
    printf("order=%s\n", order.c_str());
    return 0;
}
