// counterexample: stop_source cannot be compared with an int
#include <stop_token>
int main() { std::stop_source s; return (int)(s == 1); }
