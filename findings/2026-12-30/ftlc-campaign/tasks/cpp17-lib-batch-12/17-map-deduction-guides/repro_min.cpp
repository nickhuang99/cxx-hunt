// guide (1) with BOTH defaulted parameters supplied: map(first,last,comp,alloc)
// cppreference container/map/deduction_guides guide (1): Comp and Alloc are defaulted.
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
int main(){
    using P = std::pair<int, std::string>;
    using CP = std::pair<const int, std::string>;
    std::vector<P> v{{1, "a"}, {2, "b"}};
    std::map m(v.begin(), v.end(), std::greater<int>(), std::allocator<CP>());
    return (int)m.size();
}
