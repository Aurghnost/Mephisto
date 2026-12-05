namespace mephisto {

template <typename T>
Archetypes::Iterator Archetypes::begin() {
	ComponentsSet cs;
	constexpr auto ctx =
			std::meta::access_context::unchecked();
	template for (constexpr auto field :
			std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) 
	{
		using FieldType = typename[:std::meta::type_of(field):];
		using PointeeType = std::remove_pointer_t<FieldType>;

		TypeId ti = TypeInfo::from<PointeeType>();
		ComponentTag::Value ctag = ti->tag.value();
		cs.set(ctag);
	}
	return begin(cs);
}

template <typename C>
void Archetype::set(Archetype::Table::Id entry, const C data) {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag cmpnt(ti);
	SparseSet<C> ss = static_cast<SparseSet<C>>(_data[cmpnt]);
	C* obj = ss.find(entry);
	*obj = data;
}

template <typename T>
T Archetype::get(Archetype::Table::Id entry) {
	T obj;
	constexpr auto ctx =
			std::meta::access_context::unchecked();
	template for (constexpr auto field :
			std::define_static_array(std::meta::nonstatic_data_members_of(^^T, ctx))) 
	{
		using FieldType = typename[:std::meta::type_of(field):];
		using PointeeType = std::remove_pointer_t<FieldType>;

		TypeId ti = TypeInfo::from<PointeeType>();
		ComponentTag::Value cmpnt = ti->tag.value();
		SparseSet<PointeeType> ss = static_cast<SparseSet<PointeeType>>(_data[cmpnt]);
		obj.[:field:] = ss.get(entry);
	}
	return obj;
}

template <typename T>
void Archetype::add(Archetype::Table::Id entry, T data) {
	add_undefined(entry);

	constexpr auto ctx =
			std::meta::access_context::unchecked();
	template for (constexpr auto field :
			std::meta::nonstatic_data_members_of(^^T, ctx)) 
	{
		TypeId ti = TypeInfo::from<typename[: field :]>();
		ComponentTag cmpnt = ti->tag.value();
		SparseSet<typename[: field :]> ss = static_cast<SparseSet<typename[: field :]>>(_data[cmpnt]);
		ss.set(entry, data.[: field :]);
	}
	_size++;
}

}
