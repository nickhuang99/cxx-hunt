#include <mdspan>
#include <cstdio>
#include <utility>
int main(){
  int d[24]; for(int i=0;i<24;i++) d[i] = i;
  using ext = std::extents<std::size_t, 4, 6>;
  std::mdspan<int, ext> m(d, 4, 6);
  // submdspan with full_extent + integer (keeps rank 1)
  auto s1 = std::submdspan(m, std::full_extent, 2);
  printf("s1 %zu %d %d %d %d\n", (int)s1.extent(0), s1[0], s1[1], s1[2], s1[3]);
  // submdspan with pair slice (keeps rank 2)
  auto s2 = std::submdspan(m, std::pair{1,3}, std::pair{2,5});
  printf("s2 %zu %zu %d %d %d %d\n", (int)s2.extent(0), (int)s2.extent(1), s2[0,0], s2[0,1], s2[1,0], s2[1,1]);
  // submdspan with integer + full_extent
  auto s3 = std::submdspan(m, 2, std::full_extent);
  printf("s3 %zu %d %d\n", (int)s3.extent(0), s3[0], s3[5]);
}
