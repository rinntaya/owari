#pragma once

#include "event.h"


namespace owari {

	class OWARI_API MouseMovedEvent : public Event
	{
	public:
		MouseMovedEvent(const float x, const float y)
			: mouse_x_(x), mouse_y_(y) {}

        [[nodiscard]] float get_x() const { return mouse_x_; }
        [[nodiscard]] float get_y() const { return mouse_y_; }

		[[nodiscard]] std::string to_string() const override
		{
			std::stringstream ss;
			ss << "MouseMovedEvent: " << mouse_x_ << ", " << mouse_y_;
			return ss.str();
		}

		EVENT_CLASS_TYPE(MouseMoved)
		EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)
	private:
		float mouse_x_, mouse_y_;
	};

	class OWARI_API MouseScrolledEvent : public Event
	{
	public:
		MouseScrolledEvent(float xOffset, float yOffset)
			: offset_x_(xOffset), offset_y_(yOffset) {}

        [[nodiscard]] float get_offset_x() const { return offset_x_; }
        [[nodiscard]] float get_offset_y() const { return offset_y_; }

		[[nodiscard]] std::string to_string() const override
		{
			std::stringstream ss;
			ss << "MouseScrolledEvent: " << get_offset_x() << ", " << get_offset_y();
			return ss.str();
		}

		EVENT_CLASS_TYPE(MouseScrolled)
		EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)
	private:
		float offset_x_, offset_y_;
	};


	class OWARI_API MouseButtonEvent : public Event
	{
	public:
        [[nodiscard]] MouseCode mouse_button() const { return button_; }

		EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput | EventCategoryMouseButton)
	protected:
		explicit MouseButtonEvent(const MouseCode button)
			: button_(button) {}

		MouseCode button_;
	};

	class MouseButtonPressedEvent : public MouseButtonEvent
	{
	public:
		explicit MouseButtonPressedEvent(const MouseCode button)
			: MouseButtonEvent(button) {}

		[[nodiscard]] std::string to_string() const override
		{
			std::stringstream ss;
			ss << "MouseButtonPressedEvent: " << button_;
			return ss.str();
		}

		EVENT_CLASS_TYPE(MouseButtonPressed)
	};

	class OWARI_API MouseButtonReleasedEvent : public MouseButtonEvent
	{
	public:
		explicit MouseButtonReleasedEvent(const MouseCode button)
			: MouseButtonEvent(button) {}

		[[nodiscard]] std::string to_string() const override
		{
			std::stringstream ss;
			ss << "MouseButtonReleasedEvent: " << button_;
			return ss.str();
		}

		EVENT_CLASS_TYPE(MouseButtonReleased)
	};

}