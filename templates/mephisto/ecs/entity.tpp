
template <typename C>
Entity& Entity::add(C data) {
	add_undefined<C>();
	set<C>(data);
	return *this;
}

template <typename C, typename... Args>
Entity& Entity::add(Args&&... args) {
	add_undefined<C>();
	set<C>(std::forward<Args>(args)...);
	return *this;
}

template <typename C>
Entity& Entity::add_undefined() {
	TypeId ti = TypeInfo::from<C>();
	ComponentTag tag(ti);
	return add_undefined(tag.value());
}

template <typename C>
Entity& Entity::remove() {
	ComponentTag ctag(TypeInfo::from<C>());
	return remove(ctag.value());
}

template <typename C>
C& Entity::get() {
	return _arch->find<C>(_id.indice);
}

template <typename C>
void Entity::set(C data) {
	_arch->set<C>(_id.indice, data);
}

template <typename C, typename... Args>
void Entity::set(Args&&... args) {
	_arch->set<C>(_id.indice, std::forward<Args>(args)...);
}
