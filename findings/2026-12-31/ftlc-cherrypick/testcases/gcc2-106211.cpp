template<typename, typename>
concept any = true;

void f() {
	[]<typename... Ts>(Ts...) {
		return [](any<Ts> auto..., auto) {};
	}(0)(0, 0);
}
