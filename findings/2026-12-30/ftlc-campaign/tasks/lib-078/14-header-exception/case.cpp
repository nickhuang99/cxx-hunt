// header/exception — <exception>: exception/terminate/uncaught_exception/exception_ptr/nested_exception (C++11)
#include <exception>
#include <cstdio>
#include <stdexcept>
struct Guard {
  bool u;
  Guard(): u(std::uncaught_exception()) {}
  ~Guard(){ std::printf("dtor_uncaught=%d\n", (int)u); }
};
int main(){
  std::printf("before=%d\n", (int)std::uncaught_exception());
  try { Guard g; throw std::runtime_error("x"); }
  catch(const std::exception& e){ std::printf("caught=%s\n", e.what()); }
  std::exception_ptr p;
  std::printf("nullptr=%d\n", (int)(p==nullptr));
  try { throw std::logic_error("y"); } catch(...) { p=std::current_exception(); }
  try { if(p) std::rethrow_exception(p); } catch(const std::exception& e){ std::printf("re=%s\n", e.what()); }
  return 0;
}
