namespace mephisto {
namespace ecs {
template <typename C>
C& Archetype::set(Archetype::Table::Id entry, const C data) {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag ctag(ti);
	SparseSet<C> ss = static_cast<SparseSet<C>>(_data[ctag]);
	C* obj = ss.find(entry);
	*obj = data;
	return *obj;
}

template <typename C, typename... Args>
C& Archetype::set(Archetype::Table::Id entry, Args&&... args) {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag ctag(ti);
	SparseSet<C> ss = static_cast<SparseSet<C>>(_data[ctag]);
	C* obj = ss.find(entry);
	std::construct_at(obj, std::forward<Args>(args)...);
	return *obj;
}

template <typename C>
C& Archetype::find(Archetype::Table::Id entry) {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag ctag(ti);
	SparseSet<C> ss = static_cast<SparseSet<C>>(_data[ctag]);
	C* obj = ss.find(entry);
	return *obj;
}

template <typename C>
C& Archetype::get(size_t index) {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag ctag(ti);
	SparseSet<C> ss = static_cast<SparseSet<C>>(_data[ctag]);
	C* obj = ss.get(index);
	return *obj;
}

template <typename T>
std::size_t Archetype::add(Archetype::Table::Id entry, T data) {
	std::size_t row = add_undefined(entry);

	constexpr auto ctx = std::meta::access_context::unchecked();
	template for (constexpr auto field : std::meta::nonstatic_data_members_of(^^T, ctx)) {
		TypeId ti = TypeInfo::from<typename[:field:]>();
		ComponentTag ctag(ti);
		SparseSet<typename[:field:]> ss = static_cast<SparseSet<typename[:field:]>>(_data[ctag]);
		ss.set(entry, data.[:field:]);
	}

	return row;
}
}  // namespace ecs
}  // namespace mephisto
