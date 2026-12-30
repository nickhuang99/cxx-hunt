// negative probe: a Lockable-only type (no lock_shared/unlock_shared) cannot be used with shared_lock
#include <shared_mutex>
struct OnlyExcl { void lock() {} bool try_lock() { return true; } void unlock() {} };
int main() { OnlyExcl o; std::shared_lock<OnlyExcl> lk(o); (void)lk; return 0; }
