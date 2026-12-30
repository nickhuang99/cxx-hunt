// counterexample: stop_token has no request_stop(); must be rejected
#include <stop_token>
int main() { std::stop_token t; return (int)t.request_stop(); }
