#include <string>
constexpr int f(){ std::string s="ab"; return (int)s[5]; }  // UB at constant eval -> must be rejected
static_assert(f()==0);
int main(){}
