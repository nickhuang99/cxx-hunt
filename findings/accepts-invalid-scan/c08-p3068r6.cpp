// P3068R6 constexpr exceptions ; clang official: No
#include <stdexcept>
constexpr int f(int x){ if (x<0) throw std::runtime_error("neg"); return x; }
constexpr int a = f(1);
static_assert(a==1);
int main(){}
