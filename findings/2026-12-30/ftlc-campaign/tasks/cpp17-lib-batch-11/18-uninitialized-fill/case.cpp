#include <memory>
#include <cstdio>
#include <string>
static int alive = 0;
struct Track {
  int v;
  Track(int x) : v(x) { ++alive; }
  Track(const Track& o) : v(o.v) { ++alive; }
  ~Track() { --alive; }
};
static int bomb_copies = 0, bomb_limit = 0, bomb_dtor = 0;
struct Bomb {
  int v = 1;
  Bomb() = default;
  Bomb(const Bomb&) { ++bomb_copies; if (bomb_copies == bomb_limit) throw 42; }
  ~Bomb() { ++bomb_dtor; }
};
int main(){
  // (1) trivially copyable range
  int arr[4];
  std::uninitialized_fill(arr, arr + 4, 7);
  printf("int %d %d %d %d\n", arr[0], arr[1], arr[2], arr[3]);
  // (2) partial range fill; returns void in C++17 (ForwardIt only since C++26 [LWG 3870])
  std::uninitialized_fill(arr, arr + 2, 11);
  printf("partial %d %d %d\n", arr[0], arr[1], arr[2]);
  // (3) class type: constructed in raw storage, count prints, explicit destroy
  alignas(Track) unsigned char raw[3 * sizeof(Track)];
  Track* tp = reinterpret_cast<Track*>(raw);
  std::uninitialized_fill(tp, tp + 3, Track(9));
  printf("track %d %d %d alive=%d\n", tp[0].v, tp[1].v, tp[2].v, alive);
  std::destroy(tp, tp + 3);
  printf("destroyed alive=%d\n", alive);
  // (4) exception safety [uninitialized.fill]: objects constructed before the throw must be destroyed
  alignas(Bomb) unsigned char braw[4 * sizeof(Bomb)];
  Bomb* bp = reinterpret_cast<Bomb*>(braw);
  bomb_copies = 0; bomb_limit = 3; bomb_dtor = 0;
  bool caught = false;
  try { std::uninitialized_fill(bp, bp + 4, Bomb()); } catch (int) { caught = true; }
  printf("bomb caught=%d copies=%d dtor=%d\n", (int)caught, bomb_copies, bomb_dtor);
  // (5) empty range is a no-op
  std::uninitialized_fill(arr, arr, 99);
  printf("empty_ok=1 %d\n", arr[0]);
  // (6) uninitialized_fill_n companion
  {
    alignas(Track) unsigned char r2[2 * sizeof(Track)];
    Track* t2 = reinterpret_cast<Track*>(r2);
    Track* re = std::uninitialized_fill_n(t2, 2, Track(4));
    printf("fill_n end=%d vals=%d %d alive=%d\n", (int)(re == t2 + 2), t2[0].v, t2[1].v, alive);
    std::destroy(t2, t2 + 2);
    printf("alive_after=%d\n", alive);
  }
  const char* s = "hi";
  (void)s;
  return 0;
}
