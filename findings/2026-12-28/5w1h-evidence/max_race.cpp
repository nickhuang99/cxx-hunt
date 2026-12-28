#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
int main(){
    const int T=4, N=200000;
    std::atomic<int> x{5};
    std::vector<std::thread> th;
    for(int t=0;t<T;++t) th.emplace_back([&,t]{ for(int i=0;i<N;++i){ int v=t*N+i+10; int cur=x.load(); if(i%64==0) std::this_thread::yield(); if(v>cur) x.store(v);} });
    for(auto&q:th) q.join();
    std::cout << "load-compare-store max : " << x.load() << " (expected " << T*N+9 << ")\n";
    std::atomic<int> y{5}; th.clear();
    for(int t=0;t<T;++t) th.emplace_back([&,t]{ for(int i=0;i<N;++i){ int v=t*N+i+10; y.fetch_max(v, std::memory_order_relaxed);} });
    for(auto&q:th) q.join();
    std::cout << "fetch_max max          : " << y.load() << " (expected " << T*N+9 << ")\n";
}
