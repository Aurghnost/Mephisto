
template <typename T>
Query<T> World::query() {
	std::bitset<Archetypes::max> archs;
	archs.set();

	constexpr auto ctx =
			std::meta::access_context::unchecked();
	template for (constexpr auto field :
			std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) 
	{
		using FieldType = typename[:std::meta::type_of(field):];
		using PointeeType = std::remove_pointer_t<FieldType>;

		TypeId ti = TypeInfo::from<PointeeType>();
		ComponentTag::Value ctag = ti->tag.value();

		archs &= archetypes.components_map[ctag];
	}
	return Query<T>(archetypes.get(archs));
}
