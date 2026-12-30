#include <span>
#include <cstdio>
#include <iterator>
#include <type_traits>
int main(){
    int a[3]={1,2,3};
    std::span<int> s(a);
    std::printf("has_cbegin=%d\n", (int)(s.cbegin()!=s.cend()));
    std::printf("same_ci=%d\n", (int)std::is_same_v<std::span<int>::const_iterator, std::const_iterator<std::span<int>::iterator>>);
    std::printf("same_cri=%d\n", (int)std::is_same_v<std::span<int>::const_reverse_iterator, std::const_iterator<std::span<int>::reverse_iterator>>);
    return 0;
}
