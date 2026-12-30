#include <limits>
#include <cstdio>
// P2614R2: deprecating std::numeric_limits::has_denorm (value still usable)
int main(){ std::float_denorm_style s = std::numeric_limits<double>::has_denorm; std::printf("%d %d\n", (int)s, (int)(s == std::denorm_present)); }
