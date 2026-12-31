constexpr int x = 1;
constexpr const void* p = &x;
constexpr const char* q = static_cast<const char*>(p);
int main() { return 0; }
