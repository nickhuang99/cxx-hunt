// counterexample: a stop_source constructed with a plain int is ill-formed (nostopstate tag only)
#include <stop_token>
int main() { std::stop_source s(0); return 0; }
