#include <queue>
#include <vector>
#include <memory>
#include <cstdio>
struct D { static int live; int v; D(int x):v(x){++live;} D(const D& o):v(o.v){++live;} D(D&& o) noexcept : v(o.v){++live;} D& operator=(const D&)=default; ~D(){--live;} };
int D::live=0;
bool operator<(const D& a, const D& b){ return a.v < b.v; }
int main(){
  { std::priority_queue<D> q; q.emplace(1); q.emplace(3); q.emplace(2);
    std::printf("top=%d sz=%zu live=%d\n", q.top().v, q.size(), D::live);
    std::priority_queue<D> c(std::from_range, std::vector<D>{D(5),D(4)});
    std::printf("c_top=%d c_sz=%zu\n", c.top().v, c.size());
    std::swap(q,c);
    std::printf("swapped top=%d sz=%zu\n", q.top().v, q.size());
  }
  std::printf("after_scope_live=%d\n", D::live);
  std::priority_queue<int> p(std::from_range, std::vector<int>{3,1,2});
  std::printf("p_top=%d p_sz=%zu\n", p.top(), p.size());
  std::printf("ua=%d\n", (int)std::uses_allocator<std::priority_queue<int>, std::allocator<int>>::value);
}
