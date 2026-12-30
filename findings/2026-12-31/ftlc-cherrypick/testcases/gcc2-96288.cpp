std::bool_constant<
	std::is_trivially_copyable_v<T> && (
		std::is_trivially_copy_constructible_v<T> ||
		std::is_trivially_move_constructible_v<T> ||
		std::is_trivially_copy_assignable_v<T> ||
		std::is_trivially_move_assignable_v<T>
	)
>