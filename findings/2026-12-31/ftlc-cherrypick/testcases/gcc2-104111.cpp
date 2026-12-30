#include <concepts>
struct Op
{
	void operator()( auto x ) const = delete; // want only explicit customization in scope
};

struct S {};
static_assert( !std::invocable<Op, S> );
template<> void Op::operator()( S ) const {}  // now Op is invocable on S
static_assert( std::invocable<Op, S> );       // so should not fail ! but...
