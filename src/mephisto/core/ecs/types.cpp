#include "mephisto/core/ecs/types.hpp"

#include <iostream>

using namespace mephisto;
using namespace ecs;

TypeInfo::TypeInfo(const char *name, size_t s, uint8_t align, Destructor destructor)
	: name(name), size(s), align(align), destructor(destructor), tag(std::nullopt) {}

TypeInfo::TypeInfo(const TypeInfo &ti)
	: name(ti.name), size(ti.size), align(ti.align), destructor(ti.destructor) {}
TypeInfo::TypeInfo(const TypeInfo &&ti)
	: name(ti.name), size(ti.size), align(ti.align), destructor(ti.destructor) {}

std::ostream &operator<<(std::ostream &out, const TypeInfo &ti) {
	out << ti.name << ":" << ti.tag.value() << "[" << ti.size << "|" << ti.align
		<< "](has destructor: " << (ti.destructor != nullptr) << ")";
	return out;
}
