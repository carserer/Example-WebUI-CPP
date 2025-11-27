#pragma once

#include "webui.hpp"
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

extern const void *vfs(const char *filename, int *length);

namespace webui_oop
{

    using Event = webui::window::event;

    namespace detail
    {

        using Handler = std::function<void(Event &)>;

        struct BindingData
        {
            Handler handler;
            bool active{true};
        };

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

        inline std::unordered_map<BindingKey, BindingData *, BindingKeyHash> &bindings()
        {
            static std::unordered_map<BindingKey, BindingData *, BindingKeyHash> map;
            return map;
        }

        // Dispatcher used for all WebUI callbacks
        inline void dispatch(Event *e)
        {
            Event &ref = *e;

            auto &map = bindings();
            auto &win = e->get_window();
            auto elem = std::string(e->get_element());

            BindingKey key{&win, elem};
            auto it = map.find(key);
            if (it == map.end())
                return;

            BindingData *data = it->second;
            if (!data || !data->active)
                return;

            if (data->handler)
                data->handler(ref);
        }

        // Core implementation for binding any callable
        template <typename Callable>
        inline void bind_impl(webui::window &win,
                              std::string_view element,
                              Callable &&callable)
        {
            auto &map = bindings();
            BindingKey key{&win, std::string(element)};

            // Remove any previous binding for this (window, element)
            auto it = map.find(key);
            if (it != map.end())
            {
                BindingData *old = it->second;
                if (old)
                {
                    old->active = false;
                    old->handler = Handler{}; // release captures
                    // No delete for safety; memory impact is negligible.
                }
                map.erase(it);
            }

            // Create new binding
            auto *data = new BindingData;
            data->handler = std::forward<Callable>(callable);
            data->active = true;

            map[key] = data;

            // Optional context storage
            win.set_context(element, static_cast<void *>(data));

            // Register shared dispatcher as the WebUI callback
            win.bind(element, &dispatch);
        }

        inline void unbind_impl(webui::window &win,
                                std::string_view element)
        {
            auto &map = bindings();
            BindingKey key{&win, std::string(element)};

            auto it = map.find(key);
            if (it == map.end())
                return;

            BindingData *data = it->second;
            if (data)
            {
                data->active = false;
                data->handler = Handler{};
            }

            win.set_context(element, nullptr);
            map.erase(it);
        }

        // Global start file
        static std::string g_start_page = "index.html";

        static const void *vfs_router(const char *filename, int *length)
        {
            if (strcmp(filename, "/") == 0)
            {
                // Prepend slash for server
                static thread_local std::string tmp;
                tmp = "/" + g_start_page; // e.g. "/dashboard.html"
                filename = tmp.c_str();
            }

            return vfs(filename, length);
        }

    } // namespace detail

    // ------------------------------------------------------------------
    // Public API: bind (generic callable)
    // ------------------------------------------------------------------
    template <typename Callable>
    inline void bind(webui::window &win,
                     std::string_view element,
                     Callable &&callable)
    {
        detail::bind_impl(win, element, std::forward<Callable>(callable));
    }

    // ------------------------------------------------------------------
    // Public API: bind (member function)
    // ------------------------------------------------------------------
    template <typename T>
    inline void bind(webui::window &win,
                     std::string_view element,
                     T *instance,
                     void (T::*method)(Event &))
    {
        detail::bind_impl(win, element, [instance, method](Event &e)
                          { (instance->*method)(e); });
    }

    // ------------------------------------------------------------------
    // Public API: unbind
    // ------------------------------------------------------------------
    inline void unbind(webui::window &win,
                       std::string_view element)
    {
        detail::unbind_impl(win, element);
    }

    static std::string start_server(webui::window &win, const std::string &file)
    {
        // Store start page
        detail::g_start_page = file;

        // Install VFS middleware
        win.set_file_handler(detail::vfs_router);

        // Extract native window ID (WebUI stores it as the first field)
        size_t id = *reinterpret_cast<size_t *>(&win);

        // ALLOW PUBLIC ACCESS
        webui_set_public(id, true);

        // Start server
        const char *url = webui_start_server(id, file.c_str());
        if (!url)
            return {};

        return std::string(url);
    }

} // namespace webui_oop
