namespace std {
template<class T>
T&& declval();
}

struct ConvertibleFromAny {
	template <class V>
	ConvertibleFromAny(V);
};

void Overload(ConvertibleFromAny);

struct Variant {
	template <class T, class = decltype(Overload(std::declval<T>()))>
	Variant(T&&) = delete;
};

struct Matcher {
	Matcher() = default;
	Matcher(Variant);
private:
	Matcher(const Matcher&) = default;
};

int main() {
	Matcher m1;
	Matcher m2 = m1;  // Also try move-construction
}
