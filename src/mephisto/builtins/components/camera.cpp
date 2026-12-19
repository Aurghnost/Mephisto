#include "mephisto/builtins/components/camera.hpp"

using namespace mephisto;
using namespace math;
Camera::Camera() : _dirty(true), _up{0.f, 1.f, 0.f}, _dir{0.f, 0.f, 1.f}, _position{0.f, 0.f, 0.f} {
	_proj.fov_y = rad(45.f);
	_proj.aspect_ratio = 4.f / 3.f;
	_proj.near = 0.1f;
}

Camera::Camera(float fov_y, float aspect_ratio, float near)
	: _dirty(true), _up{0.f, 1.f, 0.f}, _dir{0.f, 0.f, 1.f}, _position{0.f, 0.f, 0.f} {
	_proj.fov_y = fov_y;
	_proj.aspect_ratio = aspect_ratio;
	_proj.near = near;
}

Camera::~Camera() {}

void Camera::set_aspect_ratio(float aspect_ratio) {
	_dirty = true;
	_proj.aspect_ratio = aspect_ratio;
}

void Camera::set_fov_y(float fov_y) {
	_dirty = true;
	_proj.fov_y = fov_y;
}

void Camera::look_at(Vector<3> at) {
	_dirty = true;
	_dir = at - _position;
}

void Camera::look_toward(Vector<3> dir) {
	_dirty = true;
	_dir = dir;
}

void Camera::set_position(Vector<3> position) {
	Vector<3> at = _position + _dir;
	_dirty = true;
	_position = position;
	_dir = at - _position;
}

Vector<3> Camera::position() const { return _position; }

Vector<3> Camera::at() const { return _position + _dir; }

Vector<3> Camera::dir() const { return _dir; }

Vector<3> Camera::up() const { return _up; }
