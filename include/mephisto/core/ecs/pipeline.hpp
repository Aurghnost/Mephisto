#ifndef _MEPHISTO_ECS_PIPELINE_H_INCLUDED
#define _MEPHISTO_ECS_PIPELINE_H_INCLUDED

#include "mephisto/core/collections/sparseset.hpp"
#include "mephisto/core/ecs/query.hpp"
#include "mephisto/core/ecs/system.hpp"

namespace mephisto {
namespace ecs {
/**
 * Pipeline holds a set of ECS world systems.
 * Each system is associated to a stage.
 * Stages are run sequentially.
 */
class Pipeline {
   public:
	Pipeline() = default;  // default Pipeline has no stages
	Pipeline(std::size_t stages) { _systems.resize(stages); }
	~Pipeline() {}

	template <typename S, typename... Args>
		requires Runnable<S, World>
	void add(std::size_t stage, Query query, Args&&... args) {
		_systems[stage].emplace_back(
			std::make_unique<S>(std::move(query), std::forward<Args>(args)...));
	}

	void run(World& world) const {
		for (std::size_t i = 0; i < _systems.size(); i++) {
			auto& stage = _systems[i];
			for (std::size_t j = 0; j < stage.size(); j++) {
				stage[j]->run(world);
			}
		}
	}

   private:
	std::vector<std::vector<std::unique_ptr<System>>> _systems;
};
}  // namespace ecs
}  // namespace mephisto

#endif	// !_MEPHISTO_ECS_PIPELINE_H_INCLUDED
