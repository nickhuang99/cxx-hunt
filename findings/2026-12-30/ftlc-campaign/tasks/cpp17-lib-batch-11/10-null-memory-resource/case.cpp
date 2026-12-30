#include <memory_resource>
#include <cstdio>
#include <cstddef>
#include <vector>
int main(){
  // null_memory_resource as the DEFAULT resource: every default-allocating pmr container must throw.
  std::pmr::memory_resource* nl = std::pmr::null_memory_resource();
  std::pmr::memory_resource* saved = std::pmr::get_default_resource();
  std::pmr::set_default_resource(nl);
  printf("default_is_null=%d\n", (int)(std::pmr::get_default_resource() == nl));
  bool t = false;
  try { std::pmr::vector<int> v; v.push_back(1); } catch (const std::bad_alloc&) { t = true; }
  printf("pmr_vector_throws=%d\n", (int)t);
  std::pmr::set_default_resource(saved);
  // explicit null resource with polymorphic_allocator
  std::pmr::polymorphic_allocator<char> pa(nl);
  bool t2 = false; try { (void)pa.allocate(1); } catch (const std::bad_alloc&) { t2 = true; }
  printf("pa_throws=%d\n", (int)t2);
  std::pmr::polymorphic_allocator<char> pb;  // default ctor -> default resource (not null now)
  printf("pb_ok=%d\n", (int)(pb.resource() == saved));
  return 0;
}
