#include <iterator>
#include <vector>
#include <iostream>
#include <string>
#include <memory>
int main(){
  std::vector<std::string> a{"x"}, b{"y"};
  using MI = std::move_iterator<std::vector<std::string>::iterator>;
  // C++20: iter_swap(move_iterator, move_iterator) swaps by move
  std::ranges::iter_swap(MI(a.begin()), MI(b.begin()));
  std::cout << "mm=" << a[0] << b[0] << "|";
  std::cout << "un=" << 1 << "|";
  // boundary: move_sentinel is not swappable (only iterators); move_iterator over raw pointers
  std::string arr[2]; arr[0]="p"; arr[1]="q";
  std::ranges::iter_swap(std::move_iterator<std::string*>(arr), std::move_iterator<std::string*>(arr + 1));
  std::cout << "mn=" << arr[0] << arr[1] << "|";
  // boundary: move-only element with move_iterator
  std::vector<std::unique_ptr<int>> u;
  u.push_back(std::make_unique<int>(1));
  u.push_back(std::make_unique<int>(2));
  std::ranges::iter_swap(std::make_move_iterator(u.begin()), std::make_move_iterator(u.begin() + 1));
  std::cout << "mo=" << *u[0] << *u[1] << "|";
  // boundary: same iterator is a no-op
  std::ranges::iter_swap(MI(a.begin()), MI(a.begin()));
  std::cout << "self=" << a[0] << "|";
  std::cout << "\n";
}
