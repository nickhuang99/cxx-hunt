#include <iterator>
#include <type_traits>
#include <vector>

int main()
{
    static_assert(std::is_same_v<std::indirectly_readable_traits<int*>::value_type, int>);
    static_assert(std::is_same_v<std::indirectly_readable_traits<const int*>::value_type, int>);

    std::vector<double> v;
    static_assert(std::is_same_v<
        std::indirectly_readable_traits<decltype(v.begin())>::value_type, double>);
}
