// counterexample: swap(stop_token, stop_source) — mismatched types
#include <stop_token>
int main() { std::stop_token t; std::stop_source s; swap(t, s); return 0; }
