#include "mephisto/ecs/archetype.hpp"
#include <cstring>

using namespace mephisto;

// Archetypes impl
Archetypes::Archetypes() {
	add(ComponentsSet{});
}
Archetypes::~Archetypes() {}

Archetype* Archetypes::add(const ComponentsSet& tagset) {
	if (_nodes.contains(tagset)) {
		return &_nodes[tagset];
	}
	
	// archetype construction:
	auto p = _nodes.try_emplace(tagset, _nodes, tagset); 

	Archetype* arch = &(*p.first).second;

	// adding reverse graph arcs:
	add_reverse_edges(arch);
	return arch;
}

Archetype* Archetypes::get(const ComponentsSet& tagset) {
	return &_nodes[tagset];
}

bool Archetypes::contains(const ComponentsSet& tagset) {
	return _nodes.contains(tagset);
}

std::size_t Archetypes::size() const {
	return _nodes.size();
}

void Archetypes::add_reverse_edges(Archetype* base_node) {
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		ArchetypeEdge e = base_node->_edges[ctag];
		Archetype* arch = e.in ? e.remove : e.add;
		if (arch != nullptr) {
			arch->_edges[ctag] = ArchetypeEdge{
				.remove = base_node,
				.in = !e.in
			};
		}
	}
}

Archetypes::Iterator::Iterator(Archetype* current) : 
	_current(current) 
{
	if (current == nullptr) {
		return;
	}
	_visited.emplace(_current);
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		ArchetypeEdge edge = _current->edge(ctag);
		if (!edge.in && edge.add != nullptr) {
			_stack.push_back(edge.add);
		}
	}
};

Archetypes::Iterator& Archetypes::Iterator::operator++() {
	_current = _stack.empty() ? nullptr : _stack.back();
	if (_current == nullptr) {
		return *this;
	}
	_stack.pop_back();
	for (;not _stack.empty() && _visited.contains(_current); _stack.pop_back()) {
		_current = _stack.back();
	}
	if (_current == nullptr) {
		return *this;
	}
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		ArchetypeEdge edge = _current->edge(ctag);
		if (!edge.in && edge.add != nullptr && !_visited.contains(edge.add)) {
			_stack.push_back(edge.add);
		}
	}
	return *this;
}


// Archetype impl
Archetype::Archetype(Archetypes::Graph& nodes, ComponentsSet cs) :
	_size(0),
	_col_count(0),
	tagset(cs)
{
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		if (cs.test(ctag)) {
			_data.try_emplace(ctag, 
					default_table_capacity, 
					default_table_max_id, 
					ComponentTag::get(ctag).get()->size
			);
			_col_count++;

			cs.set(ctag, false);
			auto search = nodes.find(cs);
			cs.set(ctag, true);
			_edges[ctag] = ArchetypeEdge{
				.remove = (search == nodes.end() ? nullptr : &search->second), 
				.in = true,
			};
		} else {
			cs.set(ctag, true);
			auto search = nodes.find(cs);
			cs.set(ctag, false);
			_edges[ctag] = ArchetypeEdge{
				.add = (search == nodes.end() ? nullptr : &search->second), 
				.in = false,
			};
		}
	}
}

/**
* Add an row to the archetype with undefined values.
* @param entry Identifier of the row to add
*/
std::size_t Archetype::add_undefined(Archetype::Table::Id entry) {
	for (auto& [cmpnt, ss] : _data) {
		ss.add_undefined(entry);
	}
	_size++;
	return _size - 1;
}

void Archetype::remove(Archetype::Table::Id entry) {
	_size--;
}

Archetype::Table::Id Archetype::size() const {
	return _size;
}

ComponentTag::Value Archetype::col_count() const {
	return _col_count;
}

std::unordered_map<ComponentTag::Value, Archetype::Table>& Archetype::data() {
	return _data;
}

std::size_t Archetype::acquire_from(Archetype& src, Archetype::Table::Id entry, ComponentTag::Value diff_tag) {
	std::size_t pos = add_undefined(entry);

	auto data = src.data();

	// copy of "src" archetype row's data to "this" archetype row's data
	for (auto it = data.begin(); it != data.end(); it++) { // each "it" gives a column
		ComponentTag::Value ctag = (*it).first;
		TypeId ti = ComponentTag::get(ctag);
		if (ctag != diff_tag) {
			SparseSet<std::byte> t = static_cast<SparseSet<std::byte>>((*it).second);
			void * data_ptr = t.find(entry, ti->size);
			set(entry, ctag, data_ptr, ti->size);
		}
	}
	
	src.remove(entry);
	return pos;
}

void Archetype::set(Archetype::Table::Id entry, ComponentTag::Value ctag, void * data_ptr, size_t data_size) {
	SparseSet<std::byte> ss = static_cast<SparseSet<std::byte>>(_data[ctag]);
	void * obj = ss.find(entry, data_size);
	memcpy(obj, data_ptr, data_size);
}

std::ostream & mephisto::operator<<(std::ostream& out, const Archetypes& graph) {
	out << "Size: " << graph._nodes.size() << std::endl;
	for (const auto& [tagset, arch] : graph._nodes) {
		out << arch;
	}
	out << "---" << std::endl;
	return out;
}

std::ostream & mephisto::operator<<(std::ostream& out, const Archetype& arch) {
	out << "Node(" << arch.tagset << "|" << &arch << ")" << std::endl;
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		ArchetypeEdge e = arch._edges[ctag];
		Archetype* to = e.in ? e.remove : e.add;
		if (to != nullptr) {
			out << ctag << " ->" << (e.in ? "- " : "+ ") << to->tagset << std::endl;
		}
	}
	return out;
}
