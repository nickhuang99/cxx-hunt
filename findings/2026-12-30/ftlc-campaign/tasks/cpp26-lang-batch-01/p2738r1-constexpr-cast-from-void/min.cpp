// minimal: constexpr static_cast from void* to a NON-similar type must be rejected
constexpr int x = 1;
constexpr const void* p = &x;
constexpr const char* q = static_cast<const char*>(p);
int main() { return 0; }
