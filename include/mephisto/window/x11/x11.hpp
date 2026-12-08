#ifndef _MEPHISTO_VULKAN_X_UTILS_H_INCLUDED
#define _MEPHISTO_VULKAN_X_UTILS_H_INCLUDED

#include <cstring>
#include <stdexcept>

#if defined(__linux__)
#include <mephisto/input/xkb.h>
#include <xcb/sync.h>
#include <xcb/xcb.h>
#endif

#include <mephisto/input/inputevent.hpp>

namespace mephisto {
	
class Window {
   public:
	enum class Flags : unsigned int { 
		None = 0, 
		FullScreen = 1 << 0, 
		Resizable = 1 << 1, 
		NoMap = 1 << 2,
		NoInput = 1 << 3,
		NoCaption = 1 << 4
	};

	Window(unsigned short width, unsigned short height, const char* caption, Flags flags);
	~Window();


#if defined(__linux__)
	xcb_connection_t* connection() { return _connection; }

	xcb_window_t window() { return _winref; }
#endif

	inline unsigned short int width() const { return _width; }
	void set_width(unsigned short int width);
	inline unsigned short int height() const { return _height; }
	void set_height(unsigned short int height);
	void rename(const char* caption);

	inline Flags flags() const { return _flags; }

	void update_events();

	const char* caption;
	InputEvent inputevent;

   private:
	void create_window(unsigned short width, unsigned short height, Flags flags);
	void create_screen(Flags flags);

	Flags _flags;

	unsigned short int _width;
	unsigned short int _height;

// System support
#if defined(__linux__)
	xcb_connection_t* _connection;
	xcb_window_t _winref;
	xcb_screen_t* _screen;
	const xcb_setup_t* _setup;
	struct AtomProperties {
		xcb_atom_t wm_protocols;
		xcb_atom_t wm_delete_window;
		xcb_atom_t _net_wm_sync_request;
		xcb_atom_t _net_wm_sync_request_counter;
		unsigned int active_properties_count;
	} _props;
	struct Sync {
		xcb_sync_counter_t counter;
		xcb_sync_int64_t value;
	} _sync;
#endif

};
	constexpr Window::Flags operator|(Window::Flags a, Window::Flags b) {
		return static_cast<Window::Flags>(
			static_cast<unsigned int>(a) |
			static_cast<unsigned int>(b)
		);
	}
	constexpr Window::Flags operator&(Window::Flags a, Window::Flags b) {
		return static_cast<Window::Flags>(
			static_cast<unsigned int>(a) &
			static_cast<unsigned int>(b)
		);
	}

	constexpr bool operator!(Window::Flags f) {
		return f == Window::Flags::None;
	}
}
#endif
