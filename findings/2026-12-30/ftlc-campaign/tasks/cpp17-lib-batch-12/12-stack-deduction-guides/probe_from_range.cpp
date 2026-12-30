// C++23 guide (5)-(6): stack(std::from_range, R) -- since C++23
#include <stack>
#include <vector>
int main(){ std::vector<int> v{1,2}; std::stack s(std::from_range, v); return (int)s.size(); }
