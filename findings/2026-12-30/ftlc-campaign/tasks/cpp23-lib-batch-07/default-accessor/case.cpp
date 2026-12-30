// default_accessor (P0009R18) — accessor policy with plain pointer data handle
#include <mdspan>
#include <type_traits>
#include <cstdio>
int main() {
    int a[3] = {7, 8, 9};
    std::default_accessor<int> acc;
    int* p = acc.offset(a, 1);
    std::printf("access=%d offset=%d elem=%d\n", acc.access(a, 2), *p,
                (int)std::is_same_v<std::default_accessor<int>::element_type, int>);
    std::printf("ref=%d ptr=%d policy=%d\n", (int)std::is_same_v<std::default_accessor<int>::reference, int&>,
                (int)std::is_same_v<std::default_accessor<int>::data_handle_type, int*>,
                (int)std::is_same_v<std::default_accessor<int>::offset_policy, std::default_accessor<int>>);
    std::default_accessor<const int> cacc(acc);   // converting ctor (U -> T)
    std::printf("caccess=%d\n", cacc.access(a, 0));
    return 0;
}
