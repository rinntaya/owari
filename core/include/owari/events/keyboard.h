#pragma once

#include "event.h"
#include "owari/keycodes.h"

namespace owari {

    class OWARI_API KeyEvent : public Event
    {
    public:
        [[nodiscard]] KeyCode get_key() const { return keycode_; }

        EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)
    protected:
        explicit KeyEvent(const KeyCode keycode)
            : keycode_(keycode) {}

        KeyCode keycode_;
    };

    class OWARI_API KeyPressedEvent final : public KeyEvent
    {
    public:
        explicit KeyPressedEvent(const KeyCode keycode, const int scancode, const bool isRepeat = false)
            : KeyEvent(keycode), scancode_(scancode), is_repeat_(isRepeat) {}

        [[nodiscard]] bool is_repeat() const { return is_repeat_; }
        [[nodiscard]] bool get_scancode() const { return scancode_; }
        [[nodiscard]] std::string to_string() const override
        {
            std::stringstream ss;
            ss << "KeyPressedEvent: " << keycode_<< "(scancode=" << scancode_ << ")" << " (repeat = " << is_repeat_ << " repeats)";
            return ss.str();
        }

        EVENT_CLASS_TYPE(KeyPressed)
    private:
        int scancode_;
        uint16_t is_repeat_;
    };

    class OWARI_API KeyReleasedEvent final : public KeyEvent
    {
    public:
        explicit KeyReleasedEvent(const KeyCode keycode, const int scancode): KeyEvent(keycode), scancode_(scancode) {}

        [[nodiscard]] bool get_scancode() const { return scancode_; }
        [[nodiscard]] std::string to_string() const override
        {
            std::stringstream ss;
            ss << "KeyReleasedEvent: " << keycode_;
            return ss.str();
        }

        EVENT_CLASS_TYPE(KeyReleased)
    private:
        int scancode_;
    };


    class OWARI_API KeyTypedEvent : public Event
    {
    public:
        explicit KeyTypedEvent(const unsigned int unicode)
            : unicode_(unicode) {}
    public:
        [[nodiscard]] unsigned int get_unicode() const { return unicode_; }
        EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)

        [[nodiscard]] std::string to_string() const override
        {
            std::stringstream ss;
            ss << "KeyTypedEvent: " << unicode_;
            return ss.str();
        }

        EVENT_CLASS_TYPE(KeyTyped)
    protected:
        unsigned int unicode_;
    };
}
