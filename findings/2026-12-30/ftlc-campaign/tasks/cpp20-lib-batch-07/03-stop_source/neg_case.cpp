// counterexample: a stop_source is not copy-assignable from a stop_token
#include <stop_token>
int main() { std::stop_source s; std::stop_token t; s = t; return 0; }
