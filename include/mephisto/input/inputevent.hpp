#pragma once
#ifndef _MEPHISTO_SYSTEM_EVENT_HPP_INCLUDED
#define _MEPHISTO_SYSTEM_EVENT_HPP_INCLUDED

#include <mephisto/input/keyboard.hpp>

namespace mephisto {
/**
 * Store an input event informations
 */
struct InputEvent {
	enum Type {
		Unknown = 0,
		Closed = 2 << 0,  //! Window received closing signal
		KeyPressed = 2 << 1,
		KeyReleased = 2 << 2,
		MouseEntered = 2 << 3,	//! Mouse cursor entered the window
		MouseLeft = 2 << 4,		//! Mouse cursor left the window
		Resized = 2 << 5,		//! Window got resized
		MouseMoved = 2 << 6,	//! Mouse moved inside the window
		MouseButtonPressed = 2 << 7,
		MouseButtonReleased = 2 << 8,
		Moved = 2 << 9	//! Window changed position
	};

	InputEvent() {}

	~InputEvent() {}

	bool test(Type t) { return (t & type) != Type::Unknown; }

	//! Stores all input details data
	union EventData {
		struct {
			Keyboard::ScanCode scancode;
		} key;
		struct {
			int x;
			int y;
			int x_root;
			int y_root;
			unsigned int state;
		} mouse;
	};
	Type type;
};
constexpr InputEvent::Type operator&(InputEvent::Type t1, InputEvent::Type t2) {
	return static_cast<InputEvent::Type>(static_cast<unsigned int>(t1) &
										 static_cast<unsigned int>(t2));
}

constexpr bool operator!(InputEvent::Type t) { return t == InputEvent::Type::Unknown; }
}  // namespace mephisto

#endif
