#include "mephisto/core/ecs/componentset.hpp"

std::ostream &mephisto::ecs::operator<<(std::ostream &out, const mephisto::ecs::ComponentsSet &cs) {
	out << "{";
	for (std::size_t ctag_i = 0; ctag_i < ComponentTag::max; ctag_i++) {
		ComponentTag::Value ctag = static_cast<ComponentTag::Value>(ctag_i);
		if (cs.test(ctag)) {
			out << (int)ctag << ",";
		}
	}
	out << "}";
	return out;
}
