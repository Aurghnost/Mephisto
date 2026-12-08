#pragma once
#ifndef _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED
#define _MEPHISTO_SYSTEM_WINDOW_HPP_INCLUDED

#include <cstring>
#include <iostream>
#include <string>

extern "C" {
#include <vulkan/vulkan.h>
#if defined(_WIN32)
#elif defined(__linux__)
#include <mephisto/input/xkb.h>
#include <xcb/sync.h>
#include <xcb/xcb.h>
#elif defined(__ANDROID__)
#endif
}

#include <mephisto/input/inputevent.hpp>
#include <mephisto/vulkan/swapchain.hpp>

namespace mephisto {
using namespace vulkan;
class Window {
   public:
	enum Flags { NoFlags = 0x0, FullScreen = 0x1, Resizable = 0x2 };

	Window(unsigned short width, unsigned short height, const char* caption, Flags flags,
		   Context& context);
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

	void update_events();

	const char* caption;
	InputEvent inputevent;

	VkSurfaceKHR surface() { return _vulkan.surface; }

	void initialize() { _vulkan.swapchain.create(&_vulkan.context, _vulkan.surface); }

	inline Swapchain& swapchain() { return _vulkan.swapchain; }

   private:
	void create_surface();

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

	// Graphics support
	struct {
		Context& context;
		VkSurfaceKHR surface;

		Swapchain swapchain;
	} _vulkan;
};
}  // namespace mephisto
#endif
