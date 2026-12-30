// negative probe: a Lockable-only type has no lock_shared (not a SharedMutex)
#include <shared_mutex>
struct OnlyExcl { void lock() {} bool try_lock() { return true; } void unlock() {} };
int main() { OnlyExcl o; o.lock_shared(); return 0; }
