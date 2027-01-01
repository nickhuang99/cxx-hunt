#include <experimental/type_traits>
#include <iostream>
#include <type_traits>

int main()
{
    std::cout << std::boolalpha
              << "negation<true_type>::value  = "
              << std::experimental::negation<std::true_type>::value << '\n'
              << "negation<false_type>::value = "
              << std::experimental::negation<std::false_type>::value << '\n'
              << "negation<is_void<int>>::value = "
              << std::experimental::negation<std::is_void<int>>::value << '\n'
              << "negation<is_void<void>>::value = "
              << std::experimental::negation<std::is_void<void>>::value << '\n';
}
