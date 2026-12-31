#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int, 4> v; v.push_back(3); std::printf("%zu %d\n", v.size(), v[0]); }
