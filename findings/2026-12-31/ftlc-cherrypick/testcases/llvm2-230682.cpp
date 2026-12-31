struct S {
	operator int();

	template<typename T> operator T();
};

void f() {
	&S::operator int;
}
