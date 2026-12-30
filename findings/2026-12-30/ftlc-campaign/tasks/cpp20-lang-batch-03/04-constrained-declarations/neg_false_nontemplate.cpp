// non-template function with a false constraint is ill-formed (no viable declaration)
void bad(int) requires (sizeof(int) == 99) {}
int main() { bad(1); return 0; }
