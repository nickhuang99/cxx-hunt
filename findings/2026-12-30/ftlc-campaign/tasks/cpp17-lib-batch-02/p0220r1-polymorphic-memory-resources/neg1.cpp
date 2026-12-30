#include <memory_resource>
int main(){
  std::pmr::monotonic_buffer_resource r;
  // memory_resource::allocate(bytes, alignment = max_align_t) requires the byte count
  void* p = r.allocate();
  (void)p;
}
