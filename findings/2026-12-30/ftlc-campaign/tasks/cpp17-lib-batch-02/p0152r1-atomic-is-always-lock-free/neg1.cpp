#include <atomic>
int main(){
  bool b = std::atomic<int>::is_always_lock_free();  // it is a constant, not a function
  (void)b;
}
