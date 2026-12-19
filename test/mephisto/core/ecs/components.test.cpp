#include <ranges>

#include "../../test_types.hpp"
#include "mephisto/core/ecs/component.hpp"
#include "mephisto/core/ecs/componentset.hpp"
#include "mephisto/core/ecs/types.hpp"
#include "mephisto/debug/unittest.hpp"

using namespace mephisto;
using namespace ecs;

void registering(Unittest &unit) {
	TypeId ti = TypeInfo::from<Transform>();
	TypeId ti1 = TypeInfo::from<Transform>();

	TypeId ti2 = TypeInfo::from<Transform2>();

	unit.assert(ti.get() == ti1.get());
	unit.assert(ti1.get() != ti2.get());

	ComponentTag tag(ti);
	ComponentTag tag1(ti1);
	ComponentTag tag2(ti2);
	unit.assert(tag == tag1);
	unit.assert(tag1 != tag2);
}

void set(Unittest &unit) {
	ComponentsSet tagset(std::type_identity<Transform>{}, std::type_identity<Transform2>{});

	unit.assert(tagset.size() == ComponentTag::max);
	unit.assert(tagset.count() == 2);

	TypeId ti = TypeInfo::from<Transform>();
	TypeId ti2 = TypeInfo::from<Transform2>();
	ComponentTag tag(ti);
	ComponentTag tag2(ti2);

	unit.assert(tagset.test(tag));
	unit.assert(tagset.test(tag2));
	for (const unsigned i : std::ranges::views::iota(0, ComponentTag::max)) {
		if (i != tag && i != tag2) {
			unit.assert_fail(tagset.test(i));
		}
	}
}

int main(int argc, char *argv[]) {
	Unittest unit;

	unit.add_test("Components types Registering", registering);
	unit.add_test("Components types Sets", set);

	unit.run(std::cerr);
	return EXIT_SUCCESS;
}
