#pragma once

#include "webui.hpp"
#include <functional>
#include <string_view>

namespace webui_oop
{
    using Event = webui::window::event;
    using Handler = std::function<void(Event *)>;

    // Bind any C++ callable (lambda, std::function, functor)
    inline void bind_lambda(webui::window &win,
                            std::string_view element,
                            Handler handler)
    {
        // Store the handler on the heap — it must outlive the binding
        auto *heap_handler = new Handler(std::move(handler));

        // Store the pointer inside WebUI's context for the given element
        win.set_context(element, static_cast<void *>(heap_handler));

        // Actual callback that WebUI will call (no captures → pure function pointer)
        win.bind(element, [](Event *e)
                 {
            auto* fn = static_cast<Handler*>(e->get_context());
            if (fn) {
                (*fn)(e);
            } });
    }

    // Bind a class member method to an element: instance + &T::method
    template <typename T>
    inline void bind_method(webui::window &win,
                            std::string_view element,
                            T *instance,
                            void (T::*method)(Event *))
    {
        bind_lambda(win, element, [instance, method](Event *e)
                    { (instance->*method)(e); });
    }

} // namespace webui_oop
