#include <vector>
constexpr auto f(std::vector<int> a) {
    contract_assert(a.size()==1);
    return a[0];
}
constexpr auto a=f({1});        // OK
constexpr auto b=f({ f({1}) }); // error: contract condition is not constant
