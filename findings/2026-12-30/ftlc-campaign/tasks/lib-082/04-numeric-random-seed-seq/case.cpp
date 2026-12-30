// numeric/random/seed seq — std::seed_seq (C++11 [rand.util.seedseq])
#include <random>
#include <cstdio>
#include <vector>
int main(){
  std::seed_seq s{1u, 2u, 3u};
  std::vector<unsigned> out(4);
  s.generate(out.begin(), out.end());
  unsigned x[5]={0};
  s.param(out.begin());            // documented API: param(...)
  std::mt19937 g(s);
  std::printf("size=%zu out0_nz=%d g=%u g2=%u\n", s.size(), out[0]!=0||out[1]!=0, g(), std::mt19937(s)());
  std::seed_seq empty;
  std::mt19937 h(empty);
  std::printf("empty_size=%zu h=%u\n", empty.size(), h());
  return 0;
}
