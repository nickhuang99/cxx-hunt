// min repro: std::vector<int>::reverse_iterator is std::reverse_iterator<std::vector<int>::iterator>
#include <iterator>
#include <vector>
#include <type_traits>
int main() {
    static_assert(std::is_same<std::vector<int>::reverse_iterator,
                               std::reverse_iterator<std::vector<int>::iterator>>::value,
                  "vector::reverse_iterator must be std::reverse_iterator<iterator>");
    return 0;
}
