// minimal repro: ISO [time.cal.last] requires `explicit last_spec() = default;`
// => `last_spec s = {};` (copy-initialization) must be ill-formed, and last_spec is not an aggregate.
// gcc 16.2.0 / clang 23.1.7: cc=1 ; ftlc 0.5.5: cc=0 (accepts) -> DIFF candidate
#include <chrono>
int main(){ std::chrono::last_spec s = {}; (void)s; return 0; }
