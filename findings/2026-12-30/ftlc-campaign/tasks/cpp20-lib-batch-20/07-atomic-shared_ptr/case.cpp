#include <memory>
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
int main(){
  // C++20: atomic_xxx(shared_ptr) free functions are deprecated (removed in C++26) but still available
  std::shared_ptr<int> p = std::make_shared<int>(1);
  std::atomic_store(&p, std::make_shared<int>(2));
  std::cout << "st=" << *std::atomic_load(&p) << "|";
  auto old = std::atomic_exchange(&p, std::make_shared<int>(3));
  std::cout << "ex=" << *old << "," << *std::atomic_load(&p) << "|";
  std::shared_ptr<int> expected = std::atomic_load(&p);
  bool ok = std::atomic_compare_exchange_strong(&p, &expected, std::make_shared<int>(4));
  std::cout << "cas=" << ok << "," << *std::atomic_load(&p) << "|";
  std::shared_ptr<int> bad = std::make_shared<int>(99);
  bool ok2 = std::atomic_compare_exchange_strong(&p, &bad, std::make_shared<int>(5));
  std::cout << "cas_fail=" << ok2 << "," << *bad << "|";
  std::cout << "lf=" << std::atomic_is_lock_free(&p) << "|";
  // C++20 std::atomic<std::shared_ptr<T>> partial specialization
  std::atomic<std::shared_ptr<int>> ap(std::make_shared<int>(10));
  std::shared_ptr<int> ld = ap.load();
  std::cout << "atom=" << *ld << "|";
  auto prev = ap.exchange(std::make_shared<int>(11));
  std::cout << "aex=" << *prev << "," << *ap.load() << "|";
  std::cout << "same=" << (ap.load() == ap.load()) << "|";
  // boundary: concurrent loads keep the pointee alive for the whole program
  std::atomic<std::shared_ptr<int>> shared(std::make_shared<int>(77));
  std::vector<std::thread> ts;
  int sum = 0; std::atomic<int> bads{0};
  for (int i = 0; i < 4; ++i) ts.emplace_back([&]{
    for (int k = 0; k < 2000; ++k) { auto s = shared.load(); if (!s || *s != 77) bads++; }
  });
  for (auto& t : ts) t.join();
  std::cout << "conc=" << bads.load() << "|";
  std::cout << "\n";
}
