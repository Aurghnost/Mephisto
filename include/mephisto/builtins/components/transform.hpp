#ifndef _MEPHISTO_BUILTINS_COMPONENTS_TRANSFORM_H_INCLUDED
#define _MEPHISTO_BUILTINS_COMPONENTS_TRANSFORM_H_INCLUDED

#include "mephisto/math/vector.hpp"

namespace mephisto {
/**
 * Represents an entity position, rotation and scale in space
 */
struct Transform {
	Transform() = default;
	Transform(math::Vector<3> position) : position(position), scale{1.f, 1.f, 1.f} {}
	Transform(math::Vector<3> position, math::Quaternion orientation)
		: position(position), orientation(orientation), scale{1.f, 1.f, 1.f} {}

	math::Vector<3> position;	   //! Space position
	math::Quaternion orientation;  //! 3D orientation
	math::Vector<3> scale;		   //! Scale along each axis
};
}  // namespace mephisto

#endif
