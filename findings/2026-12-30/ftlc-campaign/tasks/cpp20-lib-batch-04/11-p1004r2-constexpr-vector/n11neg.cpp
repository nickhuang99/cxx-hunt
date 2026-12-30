#include <vector>
constexpr int f(){ std::vector<int> v{1,2}; return v[3]; }
static_assert(f()==0);
int main(){}
