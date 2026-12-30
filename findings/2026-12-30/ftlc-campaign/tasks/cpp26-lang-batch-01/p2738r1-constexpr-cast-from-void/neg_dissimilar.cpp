constexpr int x = 1;
constexpr const void* p = &x;
constexpr const char* q = static_cast<const char*>(p);   // P2738R1: pointed-to type must be similar to the target type
int main() { return 0; }
