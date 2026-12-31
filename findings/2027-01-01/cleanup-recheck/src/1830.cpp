#include <cstdio>
#include <cstdint>
struct Base { enum Type : int32_t { TAVERN=1 }; };
struct Mid : Base {};
template<typename F, typename B> struct WithEnum : B {
	WithEnum(const typename B::Type & e) { (void)e; }
	WithEnum(int32_t n = -1) { (void)n; }
};
template<typename F, typename B> struct StaticWithEnum : WithEnum<F,B> {
	using WithEnum<F,B>::WithEnum;
};
struct BuildingID : StaticWithEnum<BuildingID, Mid> {
	using StaticWithEnum<BuildingID, Mid>::StaticWithEnum;
};
struct Town { bool hasBuilt(const BuildingID &) const { return true; } };
int main(){ Town t; return t.hasBuilt(BuildingID::TAVERN) ? 0 : 1; }
