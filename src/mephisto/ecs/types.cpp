#include "mephisto/ecs/types.hpp"

using namespace mephisto;
using namespace ecs;

TypeInfo::TypeInfo(const char * name, size_t s, uint8_t align) :
	name(name),
	size(s),
	align(align),
	tag(std::nullopt)
{}

TypeInfo::TypeInfo(const TypeInfo& ti) : 
	name(ti.name),
	size(ti.size),
	align(ti.align)
{}
TypeInfo::TypeInfo(const TypeInfo&& ti) : 
	name(ti.name),
	size(ti.size),
	align(ti.align)
{}

std::ostream& operator<<(std::ostream &out, const TypeInfo& ti) {
	out << ti.name << ":" << ti.tag.value() << "[" << ti.size << "|" << ti.align << "]";
	return out;
}
