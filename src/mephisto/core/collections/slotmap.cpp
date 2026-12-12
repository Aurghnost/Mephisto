#include "mephisto/core/collections/slotmap.hpp"

#include <stdexcept>

using namespace mephisto;

SlotMap::SlotMap(std::size_t capacity)
	: _card(0), _capacity(capacity), _limit(0), _hd(0), _buffer(new Slot[_capacity]) {
	_buffer[0].next = 1;
}
SlotMap::~SlotMap() {}

//! Is true iff the specified slot is in the map
bool SlotMap::contains(SlotMap::Slot e) const noexcept {
	if (!e.used) {
		return false;
	}
	Slot s = _buffer[e.indice];
	return s.version == e.version;
}

//! Add a slot to the slotmap and returns it
SlotMap::Slot SlotMap::add() {
	SlotMap::Slot::Index new_index = _hd;
	if (new_index >= _capacity) {
		throw std::length_error("Capacity exceeded");
	}
	SlotMap::Slot &s = _buffer[new_index];
	if (_hd == _limit) {
		_limit++;
		_hd = _limit;
		s.version = 0;
	} else {
		_hd = s.next;
	}
	s = {
		.used = true,
		.indice = new_index,
		.version = s.version,
	};
	_card++;
	return s;
}

//! Removes a slot from the slotmap
void SlotMap::remove(SlotMap::Slot e) {
	SlotMap::Slot &s = _buffer[e.indice];
	if (!s.used) {
		throw std::domain_error("Trying to remove a not existing slot");
	}
	s = {
		.used = false,
		.next = _hd,
		.version = s.version + 1,
	};
	_hd = e.indice;
	_card--;
}

std::size_t SlotMap::size() const noexcept { return _card; }
std::ostream &mephisto::operator<<(std::ostream &out, mephisto::SlotMap::Slot const &e) {
	out << "(" << e.indice << "." << e.version << ")";
	return out;
}
