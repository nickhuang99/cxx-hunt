// cppreference / w/cpp/iterator/incrementable_traits — Example (draft)
// Requirement: C++20 <iterator>
// Design purpose: expose the difference type of an iterator type; primary template reads member
// difference_type, the specialization derives it from pointer arithmetic for pointers.
#include <iterator>
#include <iostream>
#include <type_traits>

int main()
{
    using P = int*;
    using D = std::incrementable_traits<P>::difference_type;
    std::cout << "pointer diff is ptrdiff_t: " << std::is_same_v<D, std::ptrdiff_t> << '\n';
    std::cout << "sizeof diff: " << sizeof(D) << '\n';
}
