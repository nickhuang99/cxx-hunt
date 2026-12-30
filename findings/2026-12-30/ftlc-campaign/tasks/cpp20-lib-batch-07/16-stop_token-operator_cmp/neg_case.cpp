// counterexample: stop_token cannot be compared with a stop_source
#include <stop_token>
int main() { std::stop_token t; std::stop_source s; return (int)(t == s); }
