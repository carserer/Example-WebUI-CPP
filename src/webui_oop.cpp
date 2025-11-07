#include "webui_oop.hpp"

#include <string>
#include <unordered_map>

namespace webui_oop
{

    using Event = webui::window::event;
    using Handler = std::function<void(Event *)>;

    struct BindingKey
    {
        const webui::window *window{};
        std::string element;

        bool operator==(const BindingKey &other) const noexcept
        {
            return window == other.window && element == other.element;
        }
    };

    struct BindingKeyHash
    {
        std::size_t operator()(const BindingKey &k) const noexcept
        {
            std::size_t h1 = std::hash<const webui::window *>{}(k.window);
            std::size_t h2 = std::hash<std::string>{}(k.element);
            return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
        }
    };

    struct BindingData
    {
        Handler handler;
        bool active{true};
    };

    static std::unordered_map<BindingKey, BindingData *, BindingKeyHash> &bindings()
    {
        static std::unordered_map<BindingKey, BindingData *, BindingKeyHash> map;
        return map;
    }

    // Shared dispatcher: this is what WebUI actually calls
    static void dispatch(Event *e)
    {
        auto &map = bindings();

        BindingKey key{
            &e->get_window(),             // webui::window&  (C++ wrapper)
            std::string(e->get_element()) // element ID as std::string
        };

        auto it = map.find(key);
        if (it == map.end())
        {
            return; // No handler registered for this (window, element)
        }

        BindingData *data = it->second;
        if (!data || !data->active)
        {
            return;
        }

        if (data->handler)
        {
            data->handler(e);
        }
    }

    void bind_lambda(webui::window &win,
                     std::string_view element,
                     Handler handler)
    {
        auto &map = bindings();

        // 1) Create a unique key for this (window, element) pair
        BindingKey key{&win, std::string(element)};

        // 2) If a binding already exists for this key, deactivate and optionally delete it
        auto it = map.find(key);
        if (it != map.end())
        {
            BindingData *old = it->second;
            if (old)
            {
                old->active = false;
                old->handler = Handler{}; // release captured lambda resources

                // NOTE:
                // Deleting here is only safe if no WebUI event is currently being dispatched
                // in another thread that could still access this BindingData.
                //
                // If your app runs WebUI in single-threaded (blocking) mode and you perform
                // bind/unbind operations outside event callbacks, you may safely uncomment:
                //
                // delete old;
            }
            map.erase(it); // remove the old entry from the bindings map
        }

        // 3) Create a new binding
        auto *data = new BindingData;
        data->handler = std::move(handler);
        data->active = true;

        // 4) Store the new binding in the global map
        map[key] = data;

        // 5) Optionally set the context pointer in WebUI (useful if you read it elsewhere)
        win.set_context(element, static_cast<void *>(data));

        // 6) Register our shared dispatcher as the actual WebUI callback
        win.bind(element, &dispatch);
    }

    void unbind(webui::window &win,
                std::string_view element)
    {
        auto &map = bindings();

        BindingKey key{&win, std::string(element)};
        auto it = map.find(key);
        if (it == map.end())
        {
            return; // nothing to unbind
        }

        BindingData *data = it->second;
        if (data)
        {
            // Deactivate and drop the lambda (captured objects are released here)
            data->active = false;
            data->handler = Handler{};

            // Clear WebUI context for this element.
            // This will make e->get_context() return nullptr in future events.
            win.set_context(element, nullptr);

            // Optionally: delete data here if you are 100% sure there are no
            // concurrent events still using it (thread-safety concern).
            // delete data;
        }

        map.erase(it);
    }

} // namespace webui_oop
