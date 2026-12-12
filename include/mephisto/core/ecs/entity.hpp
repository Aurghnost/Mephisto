#ifndef _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED
#define _MEPHISTO_ECS_ENTITYMANAGER_H_INCLUDED

#include <cstdint>
#include <functional>

#include "mephisto/core/ecs/archetype.hpp"
#include "mephisto/core/ecs/entity.fwd.hpp"
#include "mephisto/core/ecs/world.fwd.hpp"

namespace mephisto {
namespace ecs {
/**
 * A game entity is represented by a single Id.
 * All entities have unique Id thanks to a SlotMap.
 * The Entity class allows to manipulate an Entity property in the world:
 * - adding components
 * - removing components
 */
class Entity {
   public:
	using Id = SlotMap::Slot;
	using Record = struct {
		Archetype* arch;			 //! Archetype which contains the entity's data
		Archetype::Table::Id entry;	 //! Index of the entity's data in the archetype tables
	};
	Entity(World& em, Id id);
	~Entity() = default;

	/**
	 * Fetch a reference to one of the entity components data
	 */
	template <typename C>
	C& get();

	/**
	 * Set one the entity components data.
	 * @param data component's data
	 */
	template <typename C>
	void set(C data);

	/**
	 * Set one the entity components data.
	 * The component is constructed in-place
	 * @param args component constructor arguments
	 */
	template <typename C, typename... Args>
	void set(Args&&... args);

	/**
	 * Add a component given it's type, with initialized data
	 */
	template <typename C>
	Entity& add(C data);

	/**
	 * Add a component initialized by forwarding arguments
	 */
	template <typename C, typename... Args>
	Entity& add(Args&&... args);

	/**
	 * Add a uninitialized component given it's type
	 */
	template <typename C>
	Entity& add_undefined();

	/**
	 * Add a uninitialized component given it's tag
	 */
	Entity& add_undefined(ComponentTag::Value ctag);

	/**
	 * Remove a component given it's type
	 */
	template <typename C>
	Entity& remove();

	/**
	 * Remove a component given it's tag
	 */
	Entity& remove(ComponentTag::Value ctag);

	Id id() const noexcept { return _id; }

   private:
	Archetype* _arch;  //! Pointer to the archetype holding the entity
	World& _em;		   //! Reference to the world the entity belongs to
	Id _id;			   //! Entity's id
};

#include "mephisto/core/ecs/entity.tpp"
}  // namespace ecs
}  // namespace mephisto
template <>
struct std::hash<mephisto::ecs::Entity::Record> {
	std::size_t operator()(const mephisto::ecs::Entity::Record& rec) const noexcept {
		return std::hash<mephisto::ecs::Archetype*>{}(rec.arch) ^
			   std::hash<mephisto::ecs::Archetype::Table::Id>{}(rec.entry);
	}
};

#endif
