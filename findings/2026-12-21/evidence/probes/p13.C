// constexpr vector erase/resize in C++20
#include <vector>
constexpr bool test(){ std::vector<int> v{1,2,3}; v.erase(v.begin()+1); return v.size()==2; }
static_assert(test());
int main(){}
