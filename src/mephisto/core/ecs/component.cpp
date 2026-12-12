#include "mephisto/core/ecs/component.hpp"

#include "mephisto/core/ecs/types.hpp"

using namespace mephisto;
using namespace ecs;

ComponentTag::ComponentTag(TypeId tip) {
	TypeInfo *ti = tip.get();
	if (ti->tag.has_value()) {
		_value = ti->tag.value();
		return;
	}
	if (ComponentTag::_registered.size() == 1 << max_bits) {
		throw std::range_error("Maximum components count has been reached.");
	}
	ComponentTag::_registered.push_back(tip);
	ti->tag = ComponentTag::_registered.size() - 1;
	_value = ti->tag.value();
}
ComponentTag::Value ComponentTag::value() const { return _value; }

TypeId ComponentTag::get(ComponentTag ctag) { return _registered[ctag]; }

TypeId ComponentTag::get(ComponentTag::Value ctag) { return _registered[ctag]; }

ComponentTag::operator ComponentTag::Value() const { return _value; }
