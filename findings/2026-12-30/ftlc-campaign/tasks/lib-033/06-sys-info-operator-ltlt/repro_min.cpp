// C++20 [chrono.sysinfo.observers] operator<<(ostream&, const sys_info&) is required
#include <chrono>
#include <sstream>
int main(){ std::chrono::sys_info si{}; std::ostringstream os; os << si; return 0; }
