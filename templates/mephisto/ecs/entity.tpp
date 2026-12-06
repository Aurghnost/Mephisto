
template <typename C>
Entity& Entity::add(C component) {
	add<C>();
	_arch->set<C>(_id.indice, component);
	return *this;
}

template <typename C>
Entity& Entity::add() {
	auto ctag = TypeInfo::from<C>()->tag.value();
	return add(ctag);
}

template <typename C>
Entity& Entity::remove() {
	auto ctag = TypeInfo::from<C>()->tag.value();
	return remove(ctag);
}
