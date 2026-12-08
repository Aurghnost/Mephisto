
template <typename... Args>
Query World::query() {
	ComponentsSet tagset;

	template for (auto t : {std::type_identity<Args>{}...}) {
		using T = typename decltype(t)::type;

		tagset.set_component<T>();
	}
	return query(tagset);
}
