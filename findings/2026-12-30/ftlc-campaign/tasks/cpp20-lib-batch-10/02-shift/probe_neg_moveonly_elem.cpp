#include <algorithm>
#include <vector>
#include <memory>
int main(){ std::vector<std::unique_ptr<int>> a; a.push_back(std::make_unique<int>(1)); a.push_back(std::make_unique<int>(2)); a.push_back(std::make_unique<int>(3));
  std::shift_left(a.begin(), a.end(), 1); return a[0] ? *a[0] : 0; }
