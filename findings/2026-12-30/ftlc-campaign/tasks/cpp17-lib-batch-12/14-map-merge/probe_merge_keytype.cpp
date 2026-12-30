// merge across different key_type: shows the ftlc side actually splices nodes and
// re-reads the long key/value as int (output 1=10 3=0 4=0, source emptied)
#include <map>
#include <cstdio>
int main(){ std::map<int,int> a{{1,10}}; std::map<long,int> b{{3,300},{4,400}}; a.merge(b);
  for (auto& kv : a) printf("%d=%d ", kv.first, kv.second); printf("| a=%zu b=%zu\n", a.size(), b.size()); return 0; }
