#include "mephisto/core/ecs/archetype.hpp"

#include <cstring>

using namespace mephisto;
using namespace ecs;

// Archetypes impl
Archetypes::Archetypes() : _id_pool(Archetypes::max) { add(ComponentsSet{}); }
Archetypes::~Archetypes() {}

Archetype &Archetypes::add(const ComponentsSet &tagset) {
	if (_nodes.contains(tagset)) {
		return _nodes.at(tagset);
	}

	Archetypes::Id id = _id_pool.add();

	// archetype construction:
	auto p = _nodes.try_emplace(tagset, id, tagset);

	_archetypes[id.indice] = &(*p.first).second;

	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);

		if (tagset.test(ctag)) {
			components_map[ctag].set(id.indice);
		}
	}

	return (*p.first).second;
}

void Archetypes::remove(const ComponentsSet &tagset) {
	if (!_nodes.contains(tagset)) {
		return;
	}

	Archetype &arch = _nodes[tagset];

	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);

		if (tagset.test(ctag)) {
			components_map[ctag].set(arch._id.indice, false);
		}
	}

	_archetypes[arch._id.indice] = nullptr;
	_id_pool.remove(arch._id);
}

Archetype &Archetypes::get(const ComponentsSet &tagset) { return _nodes.at(tagset); }

Archetype &Archetypes::get(Archetypes::Id id) { return *_archetypes[id.indice]; }

std::vector<Archetype *> Archetypes::get(const std::bitset<Archetypes::max> &archs_ids) {
	std::vector<Archetype *> v;
	for (Archetypes::Id::Index id = 0; id < Archetypes::max; id++) {
		if (archs_ids.test(id)) {
			v.emplace_back(_archetypes[id]);
		}
	}
	return v;
}

bool Archetypes::contains(const ComponentsSet &tagset) { return _nodes.contains(tagset); }

std::size_t Archetypes::size() const { return _nodes.size(); }

// Archetype impl
Archetype::Archetype(Archetypes::Id id, ComponentsSet cs)
	: tagset(cs), _size(0), _col_count(0), _id(id) {
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		if (cs.test(ctag)) {
			_data.try_emplace(ctag, default_table_capacity, default_table_max_id,
							  ComponentTag::get(ctag).get()->size);
			_col_count++;
		}
	}
}

Archetype::~Archetype() {
	for (auto &[ctag, table] : _data) {
		TypeId ti = ComponentTag::get(ctag);
		if (ti->destructor != nullptr) {
			table.each((SparseSet<std::byte>::MapFunction)ti->destructor, ti->size);
		}
	}
}

/**
 * Add an row to the archetype with undefined values.
 * @param entry Identifier of the row to add
 */
std::size_t Archetype::add_undefined(Archetype::Table::Id entry) {
	for (auto &[cmpnt, ss] : _data) {
		ss.add_undefined(entry);
	}
	_size++;
	return _size - 1;
}

void Archetype::kill(Archetype::Table::Id entity) {
	for (auto &[ctag, table] : _data) {
		TypeId ti = ComponentTag::get(ctag);
		if (ti->destructor != nullptr) {
			void *obj = table.find(entity, ti->size);
			ti->destructor(obj);
		}
	}
	remove(entity);
}
void Archetype::remove(Archetype::Table::Id entry) {
	for (auto &[ctag, table] : _data) {
		TypeId ti = ComponentTag::get(ctag);
		table.remove(entry, ti->size);
	}
	_size--;
}

Archetype::Table::Id Archetype::size() const { return _size; }

ComponentTag::Value Archetype::col_count() const { return _col_count; }

std::unordered_map<ComponentTag::Value, Archetype::Table> &Archetype::data() { return _data; }

std::size_t Archetype::acquire_from(Archetype &src, Archetype::Table::Id entry,
									ComponentTag::Value diff_tag) {
	std::size_t pos = add_undefined(entry);

	auto data = src.data();

	// copy of "src" archetype row's data to "this" archetype row's data
	for (auto &[ctag, table] : data) {
		TypeId ti = ComponentTag::get(ctag);
		if (ctag != diff_tag) {
			void *data_ptr = table.find(entry, ti->size);
			set(entry, ctag, data_ptr, ti->size);
		}
	}

	src.remove(entry);
	return pos;
}

void Archetype::set(Archetype::Table::Id entry, ComponentTag::Value ctag, void *data_ptr,
					size_t data_size) {
	void *obj = _data[ctag].find(entry, data_size);
	memcpy(obj, data_ptr, data_size);
}

std::ostream &mephisto::ecs::operator<<(std::ostream &out, const Archetypes &graph) {
	out << "Size: " << graph._nodes.size() << std::endl;
	for (const auto &[tagset, arch] : graph._nodes) {
		out << arch;
	}
	out << "---" << std::endl;
	return out;
}

std::ostream &mephisto::ecs::operator<<(std::ostream &out, const Archetype &arch) {
	out << "Node(" << arch.tagset << "|" << &arch << ")" << std::endl;
	return out;
}
