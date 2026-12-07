// 探针用例：同一实例 LN<1> 出现两次
// 期望修复后：is_same == true，rc=0
#include <type_traits>

template<int N> using LN = decltype([]{ return N; });

int main() {
    return std::is_same_v<LN<1>, LN<1>> ? 0 : 1;
}
