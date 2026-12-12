#ifndef _MEPHISTO_ECS_SYSTEM_H_INCLUDED
#define _MEPHISTO_ECS_SYSTEM_H_INCLUDED

#include "mephisto/core/ecs/query.hpp"
#include "mephisto/core/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {

template <typename T, typename A>
concept Runnable = requires(T obj, A& arg) {
	{ obj.run(arg) } -> std::same_as<void>;
};

/**
 * A system is a Runnable with A:=arg that wrap a query with a run callback
 * which allows
 * - to execute code before and after the query entities parsing
 * - to maintain system specific data
 *
 */
class System {
   public:
	explicit System(Query query) : _query(std::move(query)) {}
	virtual ~System() = default;

	virtual void run(World& world) = 0;

	Query& query() { return _query; }

   private:
	Query _query;
};

#include "mephisto/core/ecs/system.tpp"
}  // namespace ecs
}  // namespace mephisto

#endif
