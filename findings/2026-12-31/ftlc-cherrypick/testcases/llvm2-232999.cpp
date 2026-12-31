typedef float m3 __attribute__((matrix_type(3, 3)));
constexpr float g() { m3 m{}; return 1; }
static_assert(g() > 0);
