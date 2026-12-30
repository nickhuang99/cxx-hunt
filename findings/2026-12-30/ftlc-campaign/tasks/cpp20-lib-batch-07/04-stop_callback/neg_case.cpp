// counterexample: stop_callback requires a callable; an int is not one
#include <stop_token>
int main() { std::stop_source s; std::stop_callback cb(s.get_token(), 42); return 0; }
