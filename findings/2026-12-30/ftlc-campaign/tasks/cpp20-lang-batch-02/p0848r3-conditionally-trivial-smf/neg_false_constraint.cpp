// P0848R3 counter-example: a defaulted default constructor whose requires
// clause is not satisfied is not a default constructor candidate -> the type
// is not default-constructible.
struct Z { Z() requires (sizeof(int) == 2) = default; int x; };
int main() { Z z; (void)z; return 0; }
