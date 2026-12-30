// guide-less CTAD: std::deque d(3) must not deduce (no guide with a single size argument)
#include <deque>
#include <type_traits>
int main() { std::deque d(3); return (int)std::is_same_v<decltype(d), std::deque<int>>; }
