#include <functional>
#include <cstdio>
struct Bonus { int v; };
class CSelector : std::function<bool(const Bonus*)>
{
	using TBase = std::function<bool(const Bonus*)>;
public:
	CSelector() = default;
	CSelector(bool (*fn)(const Bonus*)) : TBase(fn) {}
	bool operator()(const Bonus *b) const { return TBase::operator()(b); }
};
static bool f(const Bonus* b){ return b->v > 0; }
int main(){ CSelector c(&f); Bonus b{3}; std::printf("%d\n", (int)c(&b)); }
