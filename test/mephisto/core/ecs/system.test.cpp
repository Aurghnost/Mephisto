#include "../../test_types.hpp"
#include "mephisto/core/ecs/pipeline.hpp"
#include "mephisto/core/ecs/world.hpp"
#include "mephisto/debug/unittest.hpp"

using namespace mephisto;
using namespace ecs;
class TransformSystem : public System {
   public:
	TransformSystem() = default;
	TransformSystem(Query query) : System(query) { _run_counter = 0; }

	~TransformSystem() {}

	void run(World& world) override {
		_run_counter++;
		query().foreach<Transform>(world, [&](Transform* t) {
			t->x += _run_counter;
			t->y += _run_counter;
			t->z += _run_counter;
		});
	}

   private:
	int _run_counter;
};

void test_custom_system(Unittest& unit) {
	World world(1000, 5);

	Entity e1 = world.entity().add<Transform>(Transform(1, 2, 3));

	Transform& t = e1.get<Transform>();
	unit.assert(t == Transform(1, 2, 3));

	{
		Query q = world.query<Transform>();
		TransformSystem sys(q);

		sys.run(world);

		unit.assert(t == Transform(2, 3, 4));
	}
}

enum Stages { Update, SIZEOF };

void test_pipeline_creation(Unittest& unit) {
	World world(1000, 5);

	Entity e1 = world.entity().add<Transform>(Transform(1, 2, 3));

	Transform& t = e1.get<Transform>();
	unit.assert(t == Transform(1, 2, 3));

	Query q = world.query<Transform>();

	Pipeline pl(Stages::SIZEOF);
	pl.add<TransformSystem>(Stages::Update, q);

	pl.run(world);

	unit.assert(t == Transform(2, 3, 4));
}

int main(int argc, char* argv[]) {
	Unittest unit;
	unit.add_test("System creation", test_custom_system);
	unit.add_test("Pipeline creation", test_pipeline_creation);

	unit.run(std::cerr);
	return EXIT_SUCCESS;
}
