// minimal repro — chrono::abs participates for an unsigned representation (must not: [time.duration.alg]/1,
// participates only if numeric_limits<Rep>::is_signed). Known #997 section 3 quotes this exact program.
// gcc 16.2.0 / clang 23.1.7: compile rc=1 (no matching function for abs(duration<unsigned>&))
// ftlc 0.5.5:               compile rc=0, prints abs_unsigned=1
#include <chrono>
#include <cstdio>
int main() { std::chrono::duration<unsigned> d(1u); auto r = std::chrono::abs(d); printf("abs_unsigned=%u\n", r.count()); }
