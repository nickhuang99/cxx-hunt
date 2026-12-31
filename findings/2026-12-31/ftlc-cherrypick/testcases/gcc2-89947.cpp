namespace ns {
	struct A { void f(){} };
}

template<typename C> struct B { void f(){} };
struct C : public ns::A, B<C> {};

template<typename T> struct X { // NOTE: no error if X were not a template
	C getC() { return C(); } // NOTE: no error if `getC` were outside of this class
	void f() {
		// NOTE: no error if we're running this code from outside of this class: `x.getC().A...`

		getC().A::f(); // ‘A’ has not been declared
		auto c4 = getC(); c4.A::f(); // ‘A’ has not been declared
		decltype(getC()) c5 = getC(); c5.A::f(); // ‘A’ has not been declared
		C c6 = getC(); c6.A::f(); // this one works

		getC().B::f(); // ‘template<class C> struct B’ used without template parameters
		auto c1 = getC(); c1.B::f(); // ‘template<class C> struct B’ used without template parameters
		decltype(getC()) c2 = getC(); c1.B::f(); // ‘template<class C> struct B’ used without template parameters
		C c3 = getC(); c3.B::f(); // this one works
	}
};

int main() {
	X<void> x;
	x.f();
	return 0;
}
