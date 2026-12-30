// N1720 negative: a failing static_assert must be rejected at compile time
static_assert(sizeof(int) == 8, "int is not 8 bytes");
int main(){ return 0; }
