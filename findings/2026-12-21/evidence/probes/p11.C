// goto over initialization with constexpr variable in if constexpr
constexpr bool c = true;
int main(){ if constexpr (c) { int y = 1; return y; } return 0; }
