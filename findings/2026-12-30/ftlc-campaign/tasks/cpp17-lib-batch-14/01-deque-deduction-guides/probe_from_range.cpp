// C++23 P1206R7: deque(std::from_range, R&&, Alloc = Alloc()) deduction guide (since C++23)
#include <deque>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::deque d(std::from_range, v); return (int)d.size(); }
