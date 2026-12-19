// cppreference / w/cpp/utility/tuple/common_type — Example (draft, cxx-hunt agent)
// Design purpose: common_type of tuple types is the tuple of element-wise common types.
#include <iostream>
#include <tuple>
#include <type_traits>

int main()
{
    using T1 = std::tuple<int, double>;
    using T2 = std::tuple<long, float>;
    using C = std::common_type_t<T1, T2>;
    static_assert(std::is_same_v<C, std::tuple<long, double>>);
    std::cout << "common_type_t<tuple<int,double>, tuple<long,float>> = tuple<long,double>\n";
}
