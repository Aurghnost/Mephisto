#ifndef _MEPHISTO_ECS_SYSTEM_H_INCLUDED
#define _MEPHISTO_ECS_SYSTEM_H_INCLUDED

#include "mephisto/ecs/query.hpp"
#include "mephisto/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {

template <typename T, typename A>
concept Runnable = requires(T obj, A& arg) {
	{ obj.run(arg) } -> std::same_as<void>;
};
class System {
   public:
	explicit System(Query query) : _query(std::move(query)) {}
	virtual ~System() = default;

	virtual void run(World& world) = 0;

   protected:
	Query _query;
};

#include "mephisto/ecs/system.tpp"
}  // namespace ecs
}  // namespace mephisto

#endif
