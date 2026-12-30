#include <algorithm>
#include <vector>
int main(){
  std::vector<int> v{1,2,3}, o;
  // sample needs a URBG as the last argument
  std::sample(v.begin(), v.end(), std::back_inserter(o), 2);
}
