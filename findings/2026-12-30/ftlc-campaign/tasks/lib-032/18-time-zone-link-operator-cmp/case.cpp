// time_zone_link operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_zone_link/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const auto& db = get_tzdb();
  const time_zone_link& a = db.links[0]; const time_zone_link& b = db.links[1];
  std::cout << db.links.size() << "|" << (a == a) << (a != b) << "|" << a.name() << "->" << a.target() << "|" << (a <=> a == 0) << "\n";
  return 0; }
