#ifndef _MEPHISTO_BUILTINS_CAMERA_H_INCLUDED
#define _MEPHISTO_BUILTINS_CAMERA_H_INCLUDED

#include "mephisto/math/matrix.hpp"

namespace mephisto {
using namespace math;
class Camera {
   public:
	Camera();
	Camera(float fov_y, float aspect_ratio, float near);
	~Camera();

	void look_at(Vector<3> at);

	void set_position(Vector<3> position);
	void set_aspect_ratio(float aspect_ratio);
	void set_fov_y(float fov_y);

	Vector<3> position() const;
	Vector<3> at() const;
	Vector<3> dir() const;
	Vector<3> up() const;

	Matrix<4> view() {
		if (_dirty) {
			_proj.matrix = perspective(_proj.fov_y, _proj.aspect_ratio, _proj.near);
			_view = math::look_toward(_position, _dir, _up) * _proj.matrix;
			_dirty = false;
		}
		return _view;
	}

   private:
	bool _dirty;
	Vector<3> _up;
	Vector<3> _dir;
	Vector<3> _position;

	Matrix<4> _view;  //! Projection * Look At

	struct View {
		float fov_y;
		float aspect_ratio;
		float near;
		Matrix<4> matrix;
	} _proj;
};
}  // namespace mephisto

#endif	// !_MEPHISTO_BUILTINS_CAMERA_H_INCLUDED
