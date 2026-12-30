// counterexample: swap(stop_source, stop_token) is mismatched — no such overload
#include <stop_token>
int main() { std::stop_source s; std::stop_token t; swap(s, t); return 0; }
