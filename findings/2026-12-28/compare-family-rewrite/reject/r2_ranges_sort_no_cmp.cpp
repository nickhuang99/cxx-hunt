#include <algorithm>
#include <vector>
struct NoCmp { int v; };
int main(){ std::vector<NoCmp> v{{1},{2}}; std::ranges::sort(v); }
