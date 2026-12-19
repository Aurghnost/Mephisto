#ifndef _MEPHISTO_BUILTINS_CAMERA_H_INCLUDED
#define _MEPHISTO_BUILTINS_CAMERA_H_INCLUDED

#include "mephisto/math/matrix.hpp"

namespace mephisto {
using namespace math;
/**
 * World camera component.
 */
class Camera {
   public:
	/**
	 * Default camera's parameters are:
	 * - fov_y = 45°
	 * - aspect_ratio = 4/3
	 * - near = 0.1
	 */
	Camera();
	Camera(float fov_y, float aspect_ratio, float near);
	~Camera();

	/**
	 * Set the camera orientation to look at a given point in space 
	 */
	void look_at(Vector<3> at);

	/**
	 * Set the camera orientation to look toward a given direction
	 */
	void look_toward(Vector<3> dir);

	/**
	 * Set the camera position in space
	 */
	void set_position(Vector<3> position);

	/**
	 * Set the camera aspect ratio
	 */
	void set_aspect_ratio(float aspect_ratio);

	/**
	 * Set the camera field of view.
	 * @param fov_y Angle of the field of view on the Y axis.
	 *
	 * @note Aspect ratio with FoV on Y axis fully computes the FoV on X axis.
	 */
	void set_fov_y(float fov_y);

	Vector<3> position() const;
	Vector<3> at() const;
	Vector<3> dir() const;
	Vector<3> up() const;

	/**
	 * Computes the camera view matrix.
	 * The view must be multiplied with entities transform model 
	 * to get the actual rendering vertex position in vertex shaders.
	 */
	Matrix<4> view() {
		if (_dirty) {
			_proj.matrix = perspective(_proj.fov_y, _proj.aspect_ratio, _proj.near);
			_view = math::look_toward(_position, _dir, _up) * _proj.matrix;
			_dirty = false;
		}
		return _view;
	}

   private:
	bool _dirty; //! Flag for lazy view computing, set to true when a camera parameter is modified, and to false when computing it's view matrix
	Vector<3> _up; //! Camera's up vector to fix it's orientation
	Vector<3> _dir; //! Camera's direction
	Vector<3> _position; //! Camera's space position

	Matrix<4> _view;  //! Projection * Look At

	/**
	 * Camera's projection parameters and data
	 */
	struct Projection {
		float fov_y; //! Camera's field of view angle on Y axis
		float aspect_ratio; //! Camera's aspect ratio 
		float near; //! Minimal rendering world space distance 
		Matrix<4> matrix; //! Actual projection matrix
	} _proj;
};
}  // namespace mephisto

#endif	// !_MEPHISTO_BUILTINS_CAMERA_H_INCLUDED
