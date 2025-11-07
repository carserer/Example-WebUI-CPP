#pragma once

#include "webui.hpp"
#include <functional>
#include <string_view>

namespace webui_oop
{

    // Bind any C++ callable (lambda, std::function, functor)
    void bind_lambda(webui::window &win,
                     std::string_view element,
                     std::function<void(webui::window::event *)> handler);

    // "Unbind" in the sense of: stop calling the handler and release its captures.
    // The WebUI binding itself remains, but the handler becomes a no-op.
    void unbind(webui::window &win,
                std::string_view element);

    // Bind a class member method to an element: instance + &T::method
    template <typename T>
    inline void bind_method(webui::window &win,
                            std::string_view element,
                            T *instance,
                            void (T::*method)(webui::window::event *))
    {
        bind_lambda(win, element, [instance, method](webui::window::event *e)
                    { (instance->*method)(e); });
    }

} // namespace webui_oop
