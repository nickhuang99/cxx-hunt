#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_day ymd{year{2024}, month{2}, day{29}};
  std::printf("ok=%d leap=%d\n", (int)ymd.ok(), (int)year{2024}.is_leap()); }
