// [stoptoken.concepts] / P2300R10 (C++26, <stop_token>):
//   template<class Token> concept stoppable_token = requires(const Token tok){
//     typename check<Token::template callback_type>; {tok.stop_requested()} noexcept -> same_as<bool>;
//     {tok.stop_possible()} noexcept -> same_as<bool>; {Token(tok)} noexcept; }
//     && copyable<Token> && equality_comparable<Token>;
#include <stop_token>
#include <cstdio>
int main() {
  std::printf("stop_token=%d\n", (int)std::stoppable_token<std::stop_token>);
}
