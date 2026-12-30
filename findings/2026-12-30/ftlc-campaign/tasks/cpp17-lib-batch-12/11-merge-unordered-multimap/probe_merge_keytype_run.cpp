// unordered_multimap merge across different key_type
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_multimap<int,std::string> a{{1,"a"}}; std::unordered_multimap<long,std::string> b{{3L,"three"}}; a.merge(b);
  for (auto& kv : a) printf("%d=%s ", kv.first, kv.second.c_str()); printf("| a=%zu b=%zu\n", a.size(), b.size()); return 0; }
