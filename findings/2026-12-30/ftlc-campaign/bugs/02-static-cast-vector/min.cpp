#include <vector>
int main(){ auto v = static_cast<std::vector<int>>(10); return (int)v.size() == 10 ? 0 : 1; }
