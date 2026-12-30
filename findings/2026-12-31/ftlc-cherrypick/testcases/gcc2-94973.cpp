#include <range/v3/algorithm/find.hpp>
#include <vector>

auto
main() -> int
{
	struct S {
		int i{};
		auto get_i() const { return i; }
	};
	
	auto const ss = std::vector<S>(10);
	ranges::find(ss, 1, &S::get_i);
	return 0;
}

