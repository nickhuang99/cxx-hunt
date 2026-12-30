// [stoptoken.concepts] / P2300R10 (C++26, <stop_token>):
//   template<class Token> concept unstoppable_token = stoppable_token<Token>
//     && requires(const Token tok){ requires bool_constant<(!tok.stop_possible())>::value; };
#include <stop_token>
#include <cstdio>
int main() {
  std::printf("std_stop_token=%d int=%d\n",
              (int)std::unstoppable_token<std::stop_token>,
              (int)std::unstoppable_token<int>);
}
