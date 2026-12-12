
#include "mephisto/os/linux/x11/window.hpp"

using namespace mephisto;

enum WMSizeHintsFlag : uint32_t {
	WM_SIZE_NO_HINT = 0U,
	WM_SIZE_HINT_US_POSITION = 1U << 0,
	WM_SIZE_HINT_US_SIZE = 1U << 1,
	WM_SIZE_HINT_P_POSITION = 1U << 2,
	WM_SIZE_HINT_P_SIZE = 1U << 3,
	WM_SIZE_HINT_P_MIN_SIZE = 1U << 4,
	WM_SIZE_HINT_P_MAX_SIZE = 1U << 5,
	WM_SIZE_HINT_P_RESIZE_INC = 1U << 6,
	WM_SIZE_HINT_P_ASPECT = 1U << 7,
	WM_SIZE_HINT_BASE_SIZE = 1U << 8,
	WM_SIZE_HINT_P_WIN_GRAVITY = 1U << 9
};

struct WMSizeHints {
	uint32_t flags;
	int32_t x, y;
	int32_t width, height;
	int32_t min_width, min_height;
	int32_t max_width, max_height;
	int32_t width_inc, height_inc;
	int32_t min_aspect_num, min_aspect_den;
	int32_t max_aspect_num, max_aspect_den;
	int32_t base_width, base_height;
	uint32_t win_gravity;
};

void Window::create_screen() {
#if defined(__linux__)
	int screen_prefer = 0;
	_connection = xcb_connect(nullptr, !_flags.test(Flags::Unmapped) ? &screen_prefer : nullptr);
	if (xcb_connection_has_error(_connection)) {
		throw std::runtime_error("XCB connection error");
	}
	_setup = xcb_get_setup(_connection);

	if (!_flags.test(Flags::NoInput)) {
		// xcb_show_keyboard_mapping(_connection, _setup);
		// Initialize the X Keyboard (xkb) support extention
		xcb_xkb_use_extension(_connection, XCB_XKB_MAJOR_VERSION, XCB_XKB_MINOR_VERSION);

		// Set the per client detectable auto repeat flag
		xcb_xkb_per_client_flags(_connection, XCB_XKB_ID_USE_CORE_KBD,
								 XCB_XKB_PER_CLIENT_FLAG_DETECTABLE_AUTO_REPEAT, 1, 0, 0, 0);
	}
	xcb_screen_iterator_t iter = xcb_setup_roots_iterator(_setup);
	for (int s = screen_prefer; s > 0; s--) xcb_screen_next(&iter);
	_screen = iter.data;
#endif
}

void Window::create_window() {
#if defined(__linux__)
	_winref = xcb_generate_id(_connection);

	uint32_t event_mask = XCB_CW_BACK_PIXEL;

	if (!_flags.test(Flags::NoInput)) event_mask |= XCB_CW_EVENT_MASK;

	uint32_t values_list[] = {_screen->black_pixel, 0};

	xcb_create_window(
		_connection, XCB_COPY_FROM_PARENT, _winref,
		_screen->root,	// window parent
		0,				// x coord
		0,				// y coord
		_size.width, _size.height,
		0,								// border width
		XCB_WINDOW_CLASS_INPUT_OUTPUT,	// class : in 'XCB_WINDOW_CLASS_COPY_FROM_PARENT',
										// 'XCB_WINDOW_CLASS_INPUT_OUTPUT', or
										// 'XCB_WINDOW_CLASS_INPUT_ONLY'
		_screen->root_visual, event_mask, values_list);
#endif
}

Window::Window(unsigned short width, unsigned short height, const char *caption, Flags flags)
	: caption(caption), _flags(flags), _size{.width = width, .height = height} {
	create_screen();
	create_window();

#if defined(__linux__)
	if (!_flags.test(Flags::NoCaption)) {
		xcb_change_property(_connection, XCB_PROP_MODE_REPLACE, _winref,
							XCB_ATOM_WM_NAME,  // property we want to change (an atom)
							XCB_ATOM_STRING,   // type of the property (an atom)
							8,	// format -> specify 'caption' data size (8, 16 or 32)
							(uint32_t)strlen(caption), caption);
	}

	xcb_intern_atom_cookie_t wmDeleteCookie =
		xcb_intern_atom(_connection, 0, strlen("WM_DELETE_WINDOW"), "WM_DELETE_WINDOW");
	xcb_intern_atom_cookie_t wmProtocolsCookie =
		xcb_intern_atom(_connection, 0, strlen("WM_PROTOCOLS"), "WM_PROTOCOLS");
	xcb_intern_atom_cookie_t wmNormalHintsCookie =
		xcb_intern_atom(_connection, 0, strlen("WM_NORMAL_HINTS"), "WM_NORMAL_HINTS");
	xcb_intern_atom_cookie_t wmSizeHintsCookie =
		xcb_intern_atom(_connection, 0, strlen("WM_SIZE_HINTS"), "WM_SIZE_HINTS");

	xcb_intern_atom_reply_t *wmDeleteReply =
		xcb_intern_atom_reply(_connection, wmDeleteCookie, NULL);
	xcb_intern_atom_reply_t *wmProtocolsReply =
		xcb_intern_atom_reply(_connection, wmProtocolsCookie, NULL);
	xcb_intern_atom_reply_t *wmSizeHintsReply =
		xcb_intern_atom_reply(_connection, wmSizeHintsCookie, NULL);
	xcb_intern_atom_reply_t *wmNormalHintsReply =
		xcb_intern_atom_reply(_connection, wmNormalHintsCookie, NULL);

	_props.wm_delete_window = wmDeleteReply->atom;
	_props.wm_protocols = wmProtocolsReply->atom;
	_props.wm_normal_hints = wmNormalHintsReply->atom;
	_props.wm_size_hints = wmSizeHintsReply->atom;

	free(wmDeleteReply);
	free(wmProtocolsReply);
	free(wmSizeHintsReply);
	free(wmNormalHintsReply);

	xcb_atom_t properties[2] = {_props.wm_delete_window};

	xcb_change_property(_connection, XCB_PROP_MODE_REPLACE, _winref, _props.wm_protocols,
						XCB_ATOM_ATOM, 32, 2, properties);

	if (!_flags.test(Flags::NoInput)) {
		uint32_t mask = XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_KEY_PRESS |
						XCB_EVENT_MASK_KEY_RELEASE | XCB_EVENT_MASK_KEYMAP_STATE |
						XCB_EVENT_MASK_ENTER_WINDOW | XCB_EVENT_MASK_LEAVE_WINDOW |
						XCB_EVENT_MASK_STRUCTURE_NOTIFY | XCB_EVENT_MASK_POINTER_MOTION |
						XCB_EVENT_MASK_PROPERTY_CHANGE;
		xcb_change_window_attributes(_connection, _winref, XCB_CW_EVENT_MASK, &mask);
	}

	set_size_position();

	if (!_flags.test(Flags::Unmapped)) {
		xcb_map_window(_connection, _winref);
	}
	xcb_flush(_connection);
#endif

	inputevent.type = InputEvent::Unknown;
}

void Window::set_size_position() {
	struct WMSizeHints hints = {
		.flags = 0,
		.x = 0,
		.y = 0,
		.width = _size.width,
		.height = _size.height,
		.min_width = _size.width,
		.min_height = _size.height,
		.max_width = _size.width,
		.max_height = _size.height,

		.width_inc = 0,
		.height_inc = 0,
		.min_aspect_num = 0,
		.min_aspect_den = 0,
		.max_aspect_num = 0,
		.max_aspect_den = 0,
		.base_width = _size.width,
		.base_height = _size.height,
		.win_gravity = _flags.test(Flags::Resizable) ? XCB_GRAVITY_NORTH_WEST : XCB_GRAVITY_STATIC};

	if (!_flags.test(Flags::Resizable)) {
		hints.flags |= (unsigned)WM_SIZE_HINT_P_MIN_SIZE | (unsigned)WM_SIZE_HINT_P_MAX_SIZE;
	}
	if (_flags.test(Flags::Centered))
		hints.win_gravity |= XCB_GRAVITY_CENTER;
	else {
		hints.flags |= WM_SIZE_HINT_US_POSITION;
		hints.x = _position.x;
		hints.y = _position.y;
	}

	xcb_change_property(_connection, XCB_PROP_MODE_REPLACE, _winref, _props.wm_normal_hints,
						_props.wm_size_hints, 32, sizeof(struct WMSizeHints) >> 2, &hints);
}

Window::~Window() {
#if defined(__linux__)
	if (_connection) {
		if (_winref) {
			xcb_destroy_window(_connection, _winref);
			xcb_flush(_connection);
		}

		xcb_disconnect(_connection);
		_connection = nullptr;
	}
#endif
}

void Window::update_events() {
	xcb_generic_event_t *event = xcb_poll_for_event(_connection);
	if (event == nullptr) {
		return;
	}
	inputevent.type = InputEvent::Unknown;
	switch (event->response_type & XCB_EVENT_RESPONSE_TYPE_MASK) {
		case XCB_KEY_PRESS: {
			inputevent.type =
				static_cast<InputEvent::Type>(inputevent.type | InputEvent::KeyPressed);
		} break;
		case XCB_KEY_RELEASE: {
			inputevent.type =
				static_cast<InputEvent::Type>(inputevent.type | InputEvent::KeyReleased);
		} break;
		case XCB_CONFIGURE_NOTIFY: {
			xcb_configure_notify_event_t *notify = (xcb_configure_notify_event_t *)event;
			if (notify->width != _size.width || notify->height != _size.height) {
				_size = {
					.width = notify->width,
					.height = notify->height,
				};
				inputevent.type =
					static_cast<InputEvent::Type>(inputevent.type | InputEvent::Resized);
			}
			if (notify->x != _position.x || notify->y != _position.y) {
				_position = {.x = notify->x, .y = notify->y};
				inputevent.type =
					static_cast<InputEvent::Type>(inputevent.type | InputEvent::Moved);
			}
		} break;
		case XCB_CLIENT_MESSAGE: {
			xcb_client_message_event_t *cm = (xcb_client_message_event_t *)event;
			if (cm->data.data32[0] == _props.wm_delete_window) {
				inputevent.type =
					static_cast<InputEvent::Type>(inputevent.type | InputEvent::Closed);
			}
		} break;
		default: {
		}
	}
	free(event);
}
