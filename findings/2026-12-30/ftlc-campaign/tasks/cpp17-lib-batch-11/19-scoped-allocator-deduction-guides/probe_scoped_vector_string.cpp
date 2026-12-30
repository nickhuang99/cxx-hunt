// Incidental finding while writing case.cpp: std::vector<std::string,
// std::scoped_allocator_adaptor<std::allocator<std::string>>> is valid C++17
// ([allocator.adaptor]); ftlc rejects any push_back/resize with
//   ftlc: error: no matching function for call to '__ftl_range_assign(std::string, std::string, const std::scoped_allocator_adaptor<std::allocator<std::string>>)'
#include <scoped_allocator>
#include <memory>
#include <vector>
#include <string>
int main(){
  using SA = std::scoped_allocator_adaptor<std::allocator<std::string>>;
  SA sa;
  std::vector<std::string, SA> v(sa);
  v.push_back("hello");
  return v.size() == 1 ? 0 : 1;
}
