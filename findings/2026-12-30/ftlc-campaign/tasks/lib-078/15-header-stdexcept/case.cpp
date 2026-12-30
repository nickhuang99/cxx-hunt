// header/stdexcept — <stdexcept>: logic_error hierarchy, runtime_error, invalid_argument, out_of_range (C++11)
#include <stdexcept>
#include <cstdio>
#include <string>
int main(){
  try { throw std::invalid_argument("ia"); } catch(const std::logic_error& e){ std::printf("l1=%s\n", e.what()); }
  try { throw std::out_of_range("oor"); } catch(const std::logic_error& e){ std::printf("l2=%s\n", e.what()); }
  try { throw std::runtime_error("rt"); } catch(const std::exception& e){ std::printf("e1=%s\n", e.what()); }
  try { throw std::domain_error("dm"); } catch(const std::logic_error& e){ std::printf("l3=%s\n", e.what()); }
  std::string s="abc"; try { (void)s.at(10); } catch(const std::out_of_range&){ std::printf("at_oor=1\n"); }
  return 0;
}
