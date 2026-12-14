#ifndef _MEPHISTO_VULKAN_X_UTILS_H_INCLUDED
#define _MEPHISTO_VULKAN_X_UTILS_H_INCLUDED

#include <cstring>
#include <iostream>
#include <stdexcept>

#if defined(__linux__)
#include <mephisto/os/linux/x11/xkb.h>
#include <xcb/sync.h>
#include <xcb/xcb.h>
#endif

#include <mephisto/input/inputevent.hpp>

#define XCB_EVENT_RESPONSE_TYPE_MASK (~0x80)

namespace mephisto {

/**
 * X11 Window wrapper.
 */
class Window {
   public:
	/**
	 * Flags to parametrize the Window
	 */
	class Flags {
	   public:
		enum Value : unsigned int {
			None = 0,
			FullScreen = 1 << 0,
			Resizable = 1 << 1,
			Unmapped = 1 << 2,
			NoInput = 1 << 3,
			NoCaption = 1 << 4,
			Centered = 1 << 5,
		};

		Flags() = default;
		constexpr Flags(Value v) : _v(v) {}

		constexpr operator Value() const { return _v; }

		constexpr bool operator==(Flags other) { return _v == other._v; }

		constexpr bool operator!=(Flags other) { return !(*this == other); }

		constexpr bool test(Flags other) { return (_v & other._v) != Value::None; }

		constexpr Flags operator|(Flags other) {
			return Flags(static_cast<Flags::Value>(_v | other._v));
		}
		constexpr Flags operator&(Flags other) {
			return Flags(static_cast<Flags::Value>(_v & other._v));
		}
		constexpr bool operator!() { return _v == Value::None; }

	   private:
		Value _v;
	};

	Window(unsigned short width, unsigned short height, const char* caption, Flags flags);
	~Window();

#if defined(__linux__)
	xcb_connection_t* connection() { return _connection; }

	xcb_window_t window() { return _winref; }
#endif

	inline unsigned short int width() const { return _size.width; }
	void set_width(unsigned short int width);
	inline unsigned short int height() const { return _size.height; }
	void set_height(unsigned short int height);
	void rename(const char* caption);

	float aspect_ratio() { return (float)_size.width / (float)_size.height; }

	inline Flags flags() const { return _flags; }

	/**
	 * Reads and stores the window received events in [inputevent]
	 */
	void update_events();
	InputEvent inputevent;

	const char* caption;

   private:
	void create_window();
	void create_screen();

	void set_size_position();

	Flags _flags;

	struct {
		uint16_t width;
		uint16_t height;
	} _size;

	struct {
		int16_t x;
		int16_t y;
	} _position;

// System support
#if defined(__linux__)
	xcb_connection_t* _connection;	//! Connection to X11 server
	xcb_window_t _winref;			//! X11 Window ID
	xcb_screen_t* _screen;			//! Pointer to screen
	const xcb_setup_t* _setup;
	struct AtomProperties {
		xcb_atom_t wm_protocols;
		xcb_atom_t wm_delete_window;
		xcb_atom_t wm_normal_hints;
		xcb_atom_t wm_size_hints;
		unsigned int active_properties_count;
	} _props;
	// struct Sync {
	// 	xcb_sync_counter_t counter;
	// 	xcb_sync_int64_t value;
	// } _sync;
#endif
};
constexpr Window::Flags::Value operator|(Window::Flags::Value a, Window::Flags::Value b) {
	return static_cast<Window::Flags::Value>(static_cast<unsigned>(a) | static_cast<unsigned>(b));
}
constexpr Window::Flags::Value operator&(Window::Flags::Value a, Window::Flags::Value b) {
	return static_cast<Window::Flags::Value>(static_cast<unsigned>(a) & static_cast<unsigned>(b));
}
}  // namespace mephisto
#endif
