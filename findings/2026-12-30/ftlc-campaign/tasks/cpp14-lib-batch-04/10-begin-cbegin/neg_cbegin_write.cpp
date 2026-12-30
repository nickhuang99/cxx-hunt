// negative probe: cbegin returns a const_iterator, dereference is not assignable
#include <iterator>
#include <vector>
int main() { std::vector<int> v{1, 2}; *std::cbegin(v) = 5; return 0; }
