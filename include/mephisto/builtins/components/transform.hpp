#ifndef _MEPHISTO_BUILTINS_COMPONENTS_TRANSFORM_H_INCLUDED
#define _MEPHISTO_BUILTINS_COMPONENTS_TRANSFORM_H_INCLUDED

namespace mephisto {
/**
 * Represents an entity position and rotation in space
 */
struct Transform {
	float x;	  //! X coordinate
	float y;	  //! Y coordinate
	float z;	  //! Z coordinate
	float rot_x;  //! Rotation around X axis
	float rot_y;  //! Rotation around Y axis
	float rot_z;  //! Rotation around Z axis
};
}  // namespace mephisto

#endif
