#ifndef _MEPHISTO_COLLECTIONS_SLOTMAP_HPP_INCLUDED
#define _MEPHISTO_COLLECTIONS_SLOTMAP_HPP_INCLUDED

#include <cstdint>
#include <functional>
#include <memory>
#include <ostream>

namespace mephisto {
/**
 * SlotMap is a data structure allowing to register unique identifiers using versioning.
 * A slot is identified by both an [id] and a [version].
 * It allows to reuse ids when they are removed from the map with high efficiency.
 *
 * Free slots are stored in a linked list inside the slot buffer,
 * The slot map has a limit index allowing not to initialize all buffer elements.
 */
class SlotMap {
   public:
	struct Slot {
		using Index = uint64_t;
		using Version = uint32_t;
		bool used;
		union {
			Index indice;  //! Actual ID of the used slot
			Index next;	   //! Pointer to the next free slot
		};
		Version version;  //! Version of the slot ID

		//! Two slots must have same ID and version to be equals
		bool operator==(const Slot &other) const {
			return used == other.used && version == other.version && indice == other.indice;
		}
	};

	SlotMap(std::size_t capacity);
	~SlotMap();

	//! Is true iff the specified slot is in the map
	bool contains(Slot e) const noexcept;

	//! Add a slot to the slotmap and returns it
	Slot add();

	//! Removes a slot from the slotmap
	void remove(Slot e);

	//! Returns the slot map's number of elements/cardinal
	std::size_t size() const noexcept;

	friend std::ostream &operator<<(std::ostream &out, const Slot &e);

   private:
	std::size_t _card;				  //! Number of used slots
	std::size_t _capacity;			  //! Capacity of the slot buffer
	Slot::Index _limit;				  //! Index of the last used slot ever
	Slot::Index _hd;				  //! Head of the free slots linked list
	std::unique_ptr<Slot[]> _buffer;  //! Contains all slots, is an array of size _capacity
};

std::ostream &operator<<(std::ostream &out, const SlotMap::Slot &e);
}  // namespace mephisto

template <>
struct std::hash<mephisto::SlotMap::Slot> {
	std::size_t operator()(const mephisto::SlotMap::Slot &s) const noexcept {
		return std::hash<mephisto::SlotMap::Slot::Index>{}(s.indice) ^
			   std::hash<mephisto::SlotMap::Slot::Version>{}(s.version);
	}
};
#endif
