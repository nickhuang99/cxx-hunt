// unordered_multiset merge across different key_type: ftlc splices (truncates long to int), source emptied
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1}; std::unordered_multiset<long> b{3L,4L}; a.merge(b);
  for (int x : a) printf("%d ", x); printf("| a=%zu b=%zu\n", a.size(), b.size()); return 0; }
