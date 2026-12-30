#include <debugging>
int main(){ return std::is_debugger_present() ? 0 : 1; }
