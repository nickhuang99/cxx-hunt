// C++20 [chrono.sysinfo.observers] operator<<(ostream&, const local_info&) is required
#include <chrono>
#include <sstream>
int main(){ std::chrono::local_info li{}; std::ostringstream os; os << li; return 0; }
