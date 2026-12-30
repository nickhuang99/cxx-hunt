// std::as_bytes / std::as_writable_bytes (C++20, [span.objectrep] / P0553R4? span P0122R7)
// why: gives a byte view over an object's representation without manual reinterpret_cast;
//      as_writable_bytes is disabled when the element type is const.
#include <span>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <vector>
#include <type_traits>

template <class S> concept WritableBytesOk = requires(S s) { std::as_writable_bytes(s); };

int main() {
  int arr[3] = {0x01020304, 0x05060708, 0};
  std::span<int, 3> s(arr);
  auto b = std::as_bytes(s);
  std::printf("bytes_size=%zu size_bytes=%zu same=%d\n",
              (size_t)b.size(), (size_t)s.size_bytes(),
              (int)(b.size() == s.size_bytes()));
  // byte count is size_bytes = sizeof(int)*3
  std::printf("nbytes=%zu\n", (size_t)b.size());

  // writable bytes: flip a byte and observe the int changed via the little-endian view
  auto wb = std::as_writable_bytes(s);
  unsigned char lo = (unsigned char)(arr[2] & 0xff);
  wb[2 * sizeof(int)] = std::byte{0x7f};
  unsigned char lo2 = (unsigned char)(arr[2] & 0xff);
  std::printf("wrote lo: %u -> %u (endian_ok=%d)\n", lo, lo2,
              (int)(arr[2] == (int)0x7f));

  // dynamic extent span -> dynamic extent byte span
  std::vector<int> v{1, 2, 3, 4};
  std::span<int> dv(v);
  auto db = std::as_bytes(dv);
  std::printf("dyn size=%zu ext_dyn=%d\n", (size_t)db.size(),
              (int)(decltype(db)::extent == std::dynamic_extent));

  // const span: as_writable_bytes must NOT be viable (concept check)
  const int carr[2] = {1, 2};
  std::span<const int, 2> cs(carr);
  auto cb = std::as_bytes(cs);
  std::printf("const_ok=%d const_byte_size=%zu writable_const=%d writable_mut=%d\n",
              (int)std::is_same_v<decltype(cb), std::span<const std::byte, 2 * sizeof(int)>>,
              (size_t)cb.size(),
              (int)WritableBytesOk<decltype(cs)>, (int)WritableBytesOk<decltype(s)>);

  // empty span -> empty byte span
  std::span<int> es;
  std::printf("empty=%zu\n", (size_t)std::as_bytes(es).size());
  return 0;
}
