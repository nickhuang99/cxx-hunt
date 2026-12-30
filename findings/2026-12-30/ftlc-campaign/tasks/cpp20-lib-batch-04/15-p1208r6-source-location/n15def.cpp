#include <source_location>
int main(){ std::source_location l{}; return (int)l.line(); }
