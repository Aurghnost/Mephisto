#include "mephisto/core/ecs/query.hpp"

#include "mephisto/core/ecs/world.hpp"

using namespace mephisto;
using namespace ecs;

Query::Cache& Query::build(World& world) { return world.execute(*this); }
