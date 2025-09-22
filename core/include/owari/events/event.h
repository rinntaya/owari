#pragma once
#include <functional>
#include <string>


namespace owari
{
    enum class EventType
    {
        None = 0,
        WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
        AppTick, AppUpdate, AppRender,
        KeyPressed, KeyReleased, KeyTyped,
        MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
    };

    enum EventCategory
    {
        None = 0,
        EventCategoryApplication =   0b00001,
        EventCategoryInput       =   0b00010,
        EventCategoryKeyboard    =   0b00100,
        EventCategoryMouse       =   0b01000,
        EventCategoryMouseButton =   0b10000,
    };

#define EVENT_CLASS_TYPE(type) static EventType static_type() { return EventType::type; }\
                               virtual EventType event_type() const override { return static_type(); }\
                               virtual const char* get_name() const override { return #type; }

#define EVENT_CLASS_CATEGORY(category) virtual int category_flags() const override { return category; }

    class OWARI_API Event
    {
    public:
        virtual ~Event() = default;
        [[nodiscard]] virtual EventType event_type() const = 0;
        [[nodiscard]] virtual const char* get_name() const = 0;
        [[nodiscard]] virtual int category_flags() const = 0;
        [[nodiscard]] virtual std::string to_string() const { return get_name(); }

        [[nodiscard]] bool in_category(const EventCategory category) const
        {
            return category_flags() & category;
        }

    public:
        bool handled = false;
    };

    class EventDispatcher
    {
        template<typename T>
        using EventFn = std::function<bool(T&)>;

    public:
        explicit EventDispatcher(Event& event): event_(event){}

        template<typename T>
        bool dispatch(EventFn<T> func)
        {
            if (event_.event_type() == T::static_type()) {
                event_.handled |= func(*static_cast<T*>(&event_));
                return true;
            }
            return false;
        }

    private:
        Event& event_;
    };

    inline std::ostream& operator<<(std::ostream& os, const Event& e)
    {
        return os << e.to_string();
    }
}
