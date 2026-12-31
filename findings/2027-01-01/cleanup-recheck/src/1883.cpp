#include <map>
#include <string>
#include <cstdint>
struct ResBase { enum Type : int32_t { WOOD=0, GOLD=6 }; int num=0; bool operator<(const ResBase& o) const { return num<o.num; } };
template<class F, class B> struct WithEnum : B {
    WithEnum(const typename B::Type& e) { B::num=(int32_t)e; }
    WithEnum(int32_t n=0) { B::num=n; }
    bool operator<(const WithEnum& o) const { return this->num<o.num; }
};
template<class F, class B> struct StaticWithEnum : WithEnum<F,B> { using WithEnum<F,B>::WithEnum; };
struct GameResID : StaticWithEnum<GameResID, ResBase> { using StaticWithEnum<GameResID, ResBase>::StaticWithEnum; };
int main() { std::map<GameResID, std::string> m; m[0] = "x"; return (int)m.size(); }
