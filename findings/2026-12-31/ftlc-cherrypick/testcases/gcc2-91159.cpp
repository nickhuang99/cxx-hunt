class Base {
public:
	Base(int) {}

	virtual void foo() = 0;

	virtual ~Base() = default;
};

class A : virtual public Base {
public:
	A() = default; // Works with this line commented out
};

class B : public A {
public:
	B() : Base(0) {}

	void foo() override {}
};

int main() {
	B b;
}
